/* HSTMATCH module=hstp_trans_main.prx start=0x00244258 end=0x002446bc symbol=FUN_00244258 lang=c++ helpers=FUN_0024422c__Fe@0x0024422c-0x00244258 */
/* Reconstruction by an AI agent: port of request_sequence_00234158.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/sequence_list.h"

/* The empty log call of retail; the compiler sees here that it leaves the registers alone. */
static void FUN_0024422c(...)
{
}

extern "C" {
extern const char *DAT_0039cfe0[];      /* names of the sequences */
extern const char DAT_0039d148[];       /* "warning! cant request Lobby sub menu(%s)\n" */
extern const char DAT_0039d174[];       /* ">-- SEQ:%s -> %s --<\n" */
extern int DAT_003daec8;
extern int DAT_003e1a08;
extern bool DAT_003eaaf0;
extern int DAT_003f344c;
extern int DAT_003f3b50;
void FUN_00047cd0(void);
void FUN_00047ce8(void);
void FUN_00047d00(void);
int FUN_00047d1c(void);
int FUN_00047d30(void);
int FUN_00047d44(void);
void FUN_00064bcc(int, float, int, float);
void FUN_0008f0a4(int, int seq);
void FUN_0008f0f0(int seq);
int FUN_0008f0fc(void);
void FUN_001dbc60(int, int seq);
void FUN_002a48c4(float, int, int);
}

static inline bool IsLobbySubMenu(int seq)
{
    bool sub = false;
    switch (seq) {
    case 33:
    case 34:
    case 35:
    case 36:
        sub = true;
        break;
    }
    return sub;
}

static inline const char *SequenceName(int seq) { return DAT_0039cfe0[seq]; }

/* Same body as FUN_002446bc. */
static inline void PushSequence(SequenceList *self, int seq)
{
    int remaining = 9;
    int *cur = &self->cur + 9;
    do {
        remaining -= 3;
        cur[1] = cur[0];
        cur[0] = cur[-1];
        cur[-1] = cur[-2];
        cur -= 3;
    } while (remaining > 0);
    self->past[0] = self->cur;
    self->cur = seq;
}

static inline void RequestLobbyMenu(int seq)
{
    if (FUN_00047d44() == 0) {
        FUN_00047d00();
        if (IsLobbySubMenu(seq))
            FUN_0024422c(DAT_0039d148, DAT_0039cfe0[seq]);
    }
    if (DAT_003f344c != 0)
        FUN_001dbc60(DAT_003f344c, seq);
}

/* Asks for a new sequence: logs and records it, hands it to the module that runs it, and starts the fade that belongs to
   the change. */
extern "C" void FUN_00244258(SequenceList *self, int seq)
{
    if (seq != SEQ_NONE && self->cur != seq) {
        FUN_0024422c(DAT_0039d174, DAT_0039cfe0[self->cur], DAT_0039cfe0[seq]);
        if (self->locked == 0)
            PushSequence(self, seq);
        switch (seq) {
        case 0:
            if (self->locked == 0 && FUN_00047d30() == 0) {
                bool solo;
                switch (FUN_0008f0fc()) {
                case 0:
                    solo = true;
                    break;
                default:
                    solo = false;
                    break;
                }
                DAT_003eaaf0 = solo;
                FUN_00047ce8();
            }
            break;
        case 32:
        case 2:
            if (self->locked == 0)
                RequestLobbyMenu(seq);
            break;
        default:
            if (IsLobbySubMenu(seq)) {
                if (self->locked == 0)
                    RequestLobbyMenu(seq);
            } else if (self->locked == 0) {
                if (FUN_00047d1c() == 0) {
                    FUN_00047cd0();
                    FUN_0008f0f0(seq);
                } else if (DAT_003e1a08 != 0) {
                    FUN_0008f0a4(DAT_003e1a08, seq);
                }
            }
            break;
        }
    }
    bool fade = false;
    bool slide = false;
    switch (seq) {
    case 29:
    case 33:
    case 42:
    case 49:
    case 68:
    case 75:
    case 76:
    case 87:
        break;
    case 32:
        switch (self->past[0]) {
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
            fade = true;
            break;
        case 75:
        case 76:
            slide = true;
            break;
        }
        break;
    default:
        fade = true;
        break;
    }
    if (seq == 43 && self->past[0] == 49)
        fade = false;
    else if (seq == 30 && self->past[0] == 68)
        fade = false;
    if (fade)
        FUN_00064bcc(DAT_003daec8, 65535.0f, 15, 200000.0f);
    else if (slide && DAT_003f3b50 != 0)
        FUN_002a48c4(65535.0f, DAT_003f3b50, 5);
}
