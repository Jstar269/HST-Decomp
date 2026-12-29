/* HSTMATCH module=EBOOT.BIN start=0x001f20d8 end=0x001f2264 symbol=FUN_001f20d8 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared screen type, pointers in place of int, and no casts; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

typedef struct NoticeHost {
    char pad00[0x58];
    void **unk58;               /* 0x58 */
} NoticeHost;

extern NoticeHost *DAT_003415ac;
extern void FUN_001e7b48(void *);
extern const char *FUN_001fea10(int, int, int);
extern void FUN_00114168(NoticeHost *, int, const char *, int, int);
extern void FUN_0010b8cc(void *, int, int);
extern void FUN_001fb928(PrizeSub *, int, int);
extern int FUN_001155c0(NoticeHost *);
extern void FUN_00103628(NoticeHost *, int);
extern int FUN_001156d4(NoticeHost *);
extern void FUN_001f94b8(PrizeScreen *);
extern void FUN_001f4bfc(PrizeScreen *);
extern void FUN_001f483c(PrizeScreen *);

enum { NOTICE_OPEN, NOTICE_WAIT, NOTICE_LEAVE };
#define LEAVE_FRAMES 5

/* Asks the notice shown before leaving the screen: opens it, waits for the answer, and then leaves or goes back. */
void FUN_001f20d8(PrizeScreen *self)
{
    int n;
    if (self->unk44 == 0) {
        FUN_001e7b48(self->unk510);
        FUN_00114168(DAT_003415ac, 1, FUN_001fea10(0x11, 0x12, 0), 0, 0);
        FUN_0010b8cc(*DAT_003415ac->unk58, 0, 0);
        self->unk8190 = NOTICE_OPEN;
        self->unk8194 = 0;
    }
    n = self->unk8190;
    switch (n) {
    case NOTICE_OPEN:
        self->unk8190 = NOTICE_WAIT;
        break;
    case NOTICE_WAIT:
        if (FUN_001155c0(DAT_003415ac) != 0) {
            FUN_00103628(DAT_003415ac, 1);
            self->unk8198 = 1;
            if (FUN_001156d4(DAT_003415ac) == 0) {
                self->unk8190 = NOTICE_LEAVE;
                self->unk8194 = 0;
            } else {
                self->unk517 = 1;
                FUN_001f94b8(self);
            }
        }
        break;
    case NOTICE_LEAVE:
        n = self->unk8194 + 1;
        self->unk8194 = n;
        if (n > LEAVE_FRAMES)
            FUN_001fb928(&self->sub, PRIZE_MODE_LEAVE, 1);
        break;
    }
    FUN_001f4bfc(self);
    FUN_001f483c(self);
}
