/* HSTMATCH module=hstp_trans_main.prx start=0x002aec70 end=0x002af200 symbol=FUN_002aec70 lang=c++ helpers=FUN_002ad710@0x002ad710-0x002ad73c */
/* Reconstruction by an AI agent: port of recv_state_enter_0029f92c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#define HST_TEXT_BANK_SHARING
#include "hst/net_receive.h"
#include "hst/text_bank_lookup.h"

extern "C" {
extern void *DAT_003eaaac;
extern void *DAT_003ea8ec;
extern char DAT_002dbac4[];
extern char DAT_002dbb04[];
extern char DAT_002dbb18[];
extern char DAT_002dbb2c[];
extern char DAT_002dbb70[];
extern char DAT_002dbbb4[];
extern char DAT_002dbbc4[];

static void FUN_002ad710(...)
{
}
const char *FUN_0019b98c(TextBank *, int, int);
void FUN_0011fe78(void *, int, const char *, int, int);
int FUN_002a5ee0(void);
void FUN_002af200(Recv *);
int FUN_002af260(unsigned, void *);
void FUN_002af39c(Recv *);
void FUN_002af3f0(Recv *, int (*)(unsigned, void *));
int FUN_002af484(unsigned, void *);
void FUN_002c7628(int);
int FUN_002c7678(int, unsigned, void *);
int FUN_002c76a8(int);
int FUN_002c76c0(const char *, int (*)(unsigned, void *), int, int, unsigned, void *);
int FUN_002c7748(int);
void FUN_002aec70(Recv *, int);
char *FUN_001a4bcc(void *, const char *, int, char *);
TextBank *FUN_001991d4(int);
}

enum { THREAD_PRIORITY = 0x28, THREAD_STACK_SIZE = 0x18000 };

#define SETTLE_FRAMES 60
#define POLL_USEC 34000

static inline char *Text(Recv *recv, int index)
{
    return FUN_001a4bcc(DAT_003eaaac, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline char *TextCall(Recv *recv, int index)
{
    return FUN_001a4bcc(DAT_003eaaac, FUN_0019b98c(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline void WaitThread(Recv *recv)
{
    while (FUN_002c76a8(recv->thread))
        FUN_002c7628(POLL_USEC);
}

static inline void DeleteThread(Recv *recv)
{
    if (recv->thread >= 0) {
        int result = FUN_002c7748(recv->thread);
        if (result != 0)
            FUN_002ad710(DAT_002dbbc4, result);
        recv->thread = -1;
    }
}

static inline void StartThread(Recv *recv, int (*entry)(unsigned, void *))
{
    int result = FUN_002c76c0(DAT_002dbbb4, entry, THREAD_PRIORITY, THREAD_STACK_SIZE, 0, 0);
    recv->thread = result;
    if (result < 0)
        FUN_002ad710(DAT_002dbb70, result);
    Recv *arg = recv;
    if (FUN_002c7678(recv->thread, sizeof(arg), &arg) < 0)
        FUN_002ad710(DAT_002dbb2c, recv->thread);
    FUN_002ad710(DAT_002dbb18, recv->thread);
}

static inline void InstallEnd(Recv *recv)
{
    DeleteThread(recv);
    FUN_002ad710(DAT_002dbac4);
}

static inline void ShowResult(Recv *recv)
{
    if (recv->failed != 0)
        FUN_0011fe78(DAT_003ea8ec, 0, recv->message, 0, 0);
    else
        FUN_0011fe78(DAT_003ea8ec, 2, recv->message, 0, 0);
}

static inline void EnterState(Recv *recv, int state)
{
    recv->state = state;
    switch (recv->state) {
    case RECV_STATE_AWAIT_ACK:
        if (FUN_002a5ee0() == 0) {
            FUN_002ad710(DAT_002dbb04);
            FUN_0011fe78(DAT_003ea8ec, 1, TextCall(recv, 15), 0, 0);
        } else {
            FUN_002aec70(recv, RECV_STATE_CHECK_SPACE);
        }
        break;
    case RECV_STATE_TRANSFER:
        FUN_002af3f0(recv, FUN_002af484);
        break;
    case RECV_STATE_SETTLE:
        recv->wait = SETTLE_FRAMES;
        recv->progress = recv->total;
        break;
    case RECV_STATE_FINALIZE:
        FUN_0011fe78(DAT_003ea8ec, 0, TextCall(recv, 25), 0, 0);
        WaitThread(recv);
        FUN_002af39c(recv);
        FUN_002af3f0(recv, FUN_002af260);
        break;
    case RECV_STATE_END:
        FUN_002af200(recv);
        ShowResult(recv);
        break;
    }
}

/* Enters a state of the receive job and does what the state starts with: a message, the worker thread or the wait. */
extern "C" void FUN_002aec70(Recv *recv, int state)
{
    recv->state = state;
    switch (recv->state) {
    case RECV_STATE_AWAIT_ACK:
        if (FUN_002a5ee0() == 0) {
            FUN_002ad710(DAT_002dbb04);
            FUN_0011fe78(DAT_003ea8ec, 1, Text(recv, 15), 0, 0);
        } else {
            EnterState(recv, RECV_STATE_CHECK_SPACE);
        }
        break;
    case RECV_STATE_TRANSFER:
        StartThread(recv, FUN_002af484);
        break;
    case RECV_STATE_SETTLE:
        recv->wait = SETTLE_FRAMES;
        recv->progress = recv->total;
        break;
    case RECV_STATE_FINALIZE:
        FUN_0011fe78(DAT_003ea8ec, 0, Text(recv, 25), 0, 0);
        WaitThread(recv);
        DeleteThread(recv);
        StartThread(recv, FUN_002af260);
        break;
    case RECV_STATE_END:
        InstallEnd(recv);
        ShowResult(recv);
        break;
    }
}
