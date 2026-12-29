/* HSTMATCH module=hstp_trans_main.prx start=0x002004dc end=0x00200668 symbol=FUN_002004dc lang=c99 */
/* Reconstruction by an AI agent: clone of the source of FUN_001f20d8.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared screen type, pointers in place of int, and no casts; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

typedef struct NoticeHost {
    char pad00[0x58];
    void **unk58;               /* 0x58 */
} NoticeHost;

extern NoticeHost *DAT_003ea8ec;
extern void FUN_001f5d60(void *);
extern const char *FUN_0020d1e0(int, int, int);
extern void FUN_0011e940(NoticeHost *, int, const char *, int, int);
extern void FUN_00111aa4(void *, int, int);
extern void FUN_0020a040(PrizeSub *, int, int);
extern int FUN_001204dc(NoticeHost *);
extern void FUN_00108f54(NoticeHost *, int);
extern int FUN_001205f0(NoticeHost *);
extern void FUN_00207b70(PrizeScreen *);
extern void FUN_002031c4(PrizeScreen *);
extern void FUN_00202dcc(PrizeScreen *);

enum { NOTICE_OPEN, NOTICE_WAIT, NOTICE_LEAVE };
#define LEAVE_FRAMES 5

/* Asks the notice shown before leaving the screen: opens it, waits for the answer, and then leaves or goes back. */
void FUN_002004dc(PrizeScreen *self)
{
    int n;
    if (self->unk44 == 0) {
        FUN_001f5d60(self->unk510);
        FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(0x11, 0x12, 0), 0, 0);
        FUN_00111aa4(*DAT_003ea8ec->unk58, 0, 0);
        self->unk8190 = NOTICE_OPEN;
        self->unk8194 = 0;
    }
    n = self->unk8190;
    switch (n) {
    case NOTICE_OPEN:
        self->unk8190 = NOTICE_WAIT;
        break;
    case NOTICE_WAIT:
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            self->unk8198 = 1;
            if (FUN_001205f0(DAT_003ea8ec) == 0) {
                self->unk8190 = NOTICE_LEAVE;
                self->unk8194 = 0;
            } else {
                self->unk517 = 1;
                FUN_00207b70(self);
            }
        }
        break;
    case NOTICE_LEAVE:
        n = self->unk8194 + 1;
        self->unk8194 = n;
        if (n > LEAVE_FRAMES)
            FUN_0020a040(&self->sub, PRIZE_MODE_LEAVE, 1);
        break;
    }
    FUN_002031c4(self);
    FUN_00202dcc(self);
}
