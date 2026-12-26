/* HSTMATCH module=EBOOT.BIN start=0x0029f92c end=0x0029febc symbol=FUN_0029f92c lang=c++ helpers=FUN_0029e3cc@0x0029e3cc-0x0029e3f8 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The empty log stub FUN_0029e3cc is a same-file static placed by helpers=. Matching idiom: retail inlines the function into itself once; the copy is the helper EnterState here, whose own helpers are calls; both copies switch on the just-stored member. */
#pragma inline_depth(8)
#include "hst/net_receive.h"
#include "hst/text_bank_lookup.h"

extern "C" {
extern void *DAT_0034176c;
extern void *DAT_003415ac;
extern char DAT_002cba24[];
extern char DAT_002cba64[];
extern char DAT_002cba78[];
extern char DAT_002cba8c[];
extern char DAT_002cbad0[];
extern char DAT_002cbb14[];
extern char DAT_002cbb24[];

static void FUN_0029e3cc(...)
{
}
const char *FUN_0018f1ac(TextBank *, int, int);
void FUN_00115088(void *, int, const char *, int, int);
int FUN_00296c50(void);
void FUN_0029febc(Recv *);
int FUN_0029ff1c(unsigned, void *);
void FUN_002a0058(Recv *);
void FUN_002a00ac(Recv *, int (*)(unsigned, void *));
int FUN_002a0140(unsigned, void *);
void FUN_002b7888(int);
int FUN_002b78d8(int, unsigned, void *);
int FUN_002b7908(int);
int FUN_002b7920(const char *, int (*)(unsigned, void *), int, int, unsigned, void *);
int FUN_002b79a8(int);
void FUN_0029f92c(Recv *, int);
char *FUN_00198278(void *, const char *, int, char *);
TextBank *FUN_0018c9f4(int);
}

enum { THREAD_PRIORITY = 0x28, THREAD_STACK_SIZE = 0x18000 };

#define SETTLE_FRAMES 60
#define POLL_USEC 34000

static inline char *Text(Recv *recv, int index)
{
    return FUN_00198278(DAT_0034176c, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline char *TextCall(Recv *recv, int index)
{
    return FUN_00198278(DAT_0034176c, FUN_0018f1ac(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, index), sizeof(recv->text), recv->text);
}

static inline void WaitThread(Recv *recv)
{
    while (FUN_002b7908(recv->thread))
        FUN_002b7888(POLL_USEC);
}

static inline void DeleteThread(Recv *recv)
{
    if (recv->thread >= 0) {
        int result = FUN_002b79a8(recv->thread);
        if (result != 0)
            FUN_0029e3cc(DAT_002cbb24, result);
        recv->thread = -1;
    }
}

static inline void StartThread(Recv *recv, int (*entry)(unsigned, void *))
{
    int result = FUN_002b7920(DAT_002cbb14, entry, THREAD_PRIORITY, THREAD_STACK_SIZE, 0, 0);
    recv->thread = result;
    if (result < 0)
        FUN_0029e3cc(DAT_002cbad0, result);
    Recv *arg = recv;
    if (FUN_002b78d8(recv->thread, sizeof(arg), &arg) < 0)
        FUN_0029e3cc(DAT_002cba8c, recv->thread);
    FUN_0029e3cc(DAT_002cba78, recv->thread);
}

static inline void InstallEnd(Recv *recv)
{
    DeleteThread(recv);
    FUN_0029e3cc(DAT_002cba24);
}

static inline void ShowResult(Recv *recv)
{
    if (recv->failed != 0)
        FUN_00115088(DAT_003415ac, 0, recv->message, 0, 0);
    else
        FUN_00115088(DAT_003415ac, 2, recv->message, 0, 0);
}

static inline void EnterState(Recv *recv, int state)
{
    recv->state = state;
    switch (recv->state) {
    case RECV_STATE_AWAIT_ACK:
        if (FUN_00296c50() == 0) {
            FUN_0029e3cc(DAT_002cba64);
            FUN_00115088(DAT_003415ac, 1, TextCall(recv, 15), 0, 0);
        } else {
            FUN_0029f92c(recv, RECV_STATE_CHECK_SPACE);
        }
        break;
    case RECV_STATE_TRANSFER:
        FUN_002a00ac(recv, FUN_002a0140);
        break;
    case RECV_STATE_SETTLE:
        recv->wait = SETTLE_FRAMES;
        recv->progress = recv->total;
        break;
    case RECV_STATE_FINALIZE:
        FUN_00115088(DAT_003415ac, 0, TextCall(recv, 25), 0, 0);
        WaitThread(recv);
        FUN_002a0058(recv);
        FUN_002a00ac(recv, FUN_0029ff1c);
        break;
    case RECV_STATE_END:
        FUN_0029febc(recv);
        ShowResult(recv);
        break;
    }
}

/* Enters a state of the receive job and does what the state starts with: a message, the worker thread or the wait. */
extern "C" void FUN_0029f92c(Recv *recv, int state)
{
    recv->state = state;
    switch (recv->state) {
    case RECV_STATE_AWAIT_ACK:
        if (FUN_00296c50() == 0) {
            FUN_0029e3cc(DAT_002cba64);
            FUN_00115088(DAT_003415ac, 1, Text(recv, 15), 0, 0);
        } else {
            EnterState(recv, RECV_STATE_CHECK_SPACE);
        }
        break;
    case RECV_STATE_TRANSFER:
        StartThread(recv, FUN_002a0140);
        break;
    case RECV_STATE_SETTLE:
        recv->wait = SETTLE_FRAMES;
        recv->progress = recv->total;
        break;
    case RECV_STATE_FINALIZE:
        FUN_00115088(DAT_003415ac, 0, Text(recv, 25), 0, 0);
        WaitThread(recv);
        DeleteThread(recv);
        StartThread(recv, FUN_0029ff1c);
        break;
    case RECV_STATE_END:
        InstallEnd(recv);
        ShowResult(recv);
        break;
    }
}
