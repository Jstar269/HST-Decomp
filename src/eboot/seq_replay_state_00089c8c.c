/* HSTMATCH module=EBOOT.BIN start=0x00089c8c end=0x00089e9c symbol=FUN_00089c8c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/court.h"
#include "hst/pad_state.h"
#include "hst/state_obj.h"

enum { TIMER_START = 450, STATE_6 = 6, STATE_4 = 4 };
extern const int DAT_002d23c4;
extern const int DAT_002d23c8;
extern PadState *DAT_002cfc8c;
extern unsigned char DAT_003386b8;
extern Court *DAT_003402a0;
extern StateCtx *DAT_00338b44;
extern char DAT_002d23e4;
extern char DAT_002d23ec;
extern char DAT_002d23cc[];

extern void FUN_0008822c(char *, ...);
extern int FUN_0008a72c(Scene *, int);
extern void FUN_0008ab10(Scene *);
extern void FUN_0008ad40(Scene *);
extern int FUN_0008add8(Scene *);
extern int FUN_000def58(StateCtx *);
extern int FUN_000df000(StateCtx *);
extern int FUN_00118f84(Obj *);
extern int FUN_0013b868(Court *, int *);

/* The current substep is unk44. During step 2, unk48 counts updates even if there is no banner. */
void FUN_00089c8c(Scene *self)
{
    int limit = DAT_002d23c4;
    int clamp = DAT_002cfc8c->byte8b.st1 == 0;
    FUN_0008ab10(self);
    switch (self->unk44) {
    case 0:
        self->unk48 = 0;
        if (DAT_003386b8 != 0) {
            self->timer = TIMER_START;
            self->unk68 = 0;
        }
        self->unk44++;
        break;
    case 1:
        if (FUN_000def58(DAT_00338b44) != 0) {
            FUN_0008ad40(self);
            if (FUN_0008add8(self) != 0)
                self->unk44++;
        } else {
            self->unk44++;
        }
        break;
    case 2: {
        int overrideLimit = DAT_002d23c8;
        if (DAT_003402a0 != 0) {
            if (FUN_0013b868(DAT_003402a0, &overrideLimit) != 0 && !clamp)
                limit = overrideLimit;
        }
        int count = self->unk48;
        int elapsed = count + 1;
        self->unk48 = elapsed;
        if (elapsed >= limit && (self->banner == 0 || FUN_00118f84(self->banner) != 0)) {
            FUN_0008822c(DAT_002d23cc, self->unk48, clamp ? &DAT_002d23e4 : &DAT_002d23ec);
            if (FUN_000df000(DAT_00338b44) != 0 || DAT_00338b44->unk5d != 0) {
                if (FUN_0008a72c(self, 1) == 0)
                    self->unk44++;
            } else {
                if (FUN_0008a72c(self, 1) == 0)
                    self->next = STATE_6;
            }
        }
        break;
    }
    case 3:
        FUN_0008ad40(self);
        if (FUN_0008add8(self) == 0)
            break;
        self->next = STATE_4;
        break;
    }
}

