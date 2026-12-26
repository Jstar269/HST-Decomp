/* HSTMATCH module=EBOOT.BIN start=0x00234158 end=0x002345bc symbol=FUN_00234158 lang=c++ helpers=FUN_0023412c__Fe@0x0023412c-0x00234158 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sequence_list.h"

/* The empty log call of retail; the compiler sees here that it leaves the registers alone. */
static void FUN_0023412c(...)
{
}

extern "C" {
extern const char *DAT_002f471c[];      /* names of the sequences */
extern const char DAT_002f4884[];       /* "warning! cant request Lobby sub menu(%s)\n" */
extern const char DAT_002f48b0[];       /* ">-- SEQ:%s -> %s --<\n" */
extern int DAT_00331b88;
extern int DAT_003386c8;
extern bool DAT_003417b8;
extern int DAT_0034a114;
extern int DAT_0034a820;
void FUN_0004784c(void);
void FUN_00047864(void);
void FUN_0004787c(void);
int FUN_00047898(void);
int FUN_000478ac(void);
int FUN_000478c0(void);
void FUN_00063d08(int, float, int, float);
void FUN_0008d90c(int, int seq);
void FUN_0008d958(int seq);
int FUN_0008d964(void);
void FUN_001cd584(int, int seq);
void FUN_002932b8(float, int, int);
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

static inline const char *SequenceName(int seq) { return DAT_002f471c[seq]; }

/* Same body as FUN_002345bc. */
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
    if (FUN_000478c0() == 0) {
        FUN_0004787c();
        if (IsLobbySubMenu(seq))
            FUN_0023412c(DAT_002f4884, DAT_002f471c[seq]);
    }
    if (DAT_0034a114 != 0)
        FUN_001cd584(DAT_0034a114, seq);
}

/* Asks for a new sequence: logs and records it, hands it to the module that runs it, and starts the fade that belongs to
   the change. */
extern "C" void FUN_00234158(SequenceList *self, int seq)
{
    if (seq != SEQ_NONE && self->cur != seq) {
        FUN_0023412c(DAT_002f48b0, DAT_002f471c[self->cur], DAT_002f471c[seq]);
        if (self->locked == 0)
            PushSequence(self, seq);
        switch (seq) {
        case 0:
            if (self->locked == 0 && FUN_000478ac() == 0) {
                bool solo;
                switch (FUN_0008d964()) {
                case 0:
                    solo = true;
                    break;
                default:
                    solo = false;
                    break;
                }
                DAT_003417b8 = solo;
                FUN_00047864();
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
                if (FUN_00047898() == 0) {
                    FUN_0004784c();
                    FUN_0008d958(seq);
                } else if (DAT_003386c8 != 0) {
                    FUN_0008d90c(DAT_003386c8, seq);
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
        FUN_00063d08(DAT_00331b88, 65535.0f, 15, 200000.0f);
    else if (slide && DAT_0034a820 != 0)
        FUN_002932b8(65535.0f, DAT_0034a820, 5);
}
