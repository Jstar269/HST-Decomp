/* HSTMATCH module=hstp_trans_main.prx start=0x0008b34c end=0x0008b55c symbol=FUN_0008b34c lang=c99 */
/* Reconstruction by an AI agent: port of seq_replay_state_00089c8c.c from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/court.h"
#include "hst/pad_state.h"
#include "hst/state_obj.h"

enum { TIMER_START = 450, STATE_6 = 6, STATE_4 = 4 };
extern const int DAT_00378468;
extern const int DAT_0037846c;
extern PadState *DAT_003751d4;
extern unsigned char DAT_003e19f8;
extern Court *DAT_003e95e0;
extern StateCtx *DAT_003e1e84;
extern char DAT_00378488;
extern char DAT_00378490;
extern char DAT_00378470[];

extern void FUN_00089ab4(char *, ...);
extern int FUN_0008bdec(Scene *, int);
extern void FUN_0008c1d0(Scene *);
extern void FUN_0008c400(Scene *);
extern int FUN_0008c498(Scene *);
extern int FUN_000e3144(StateCtx *);
extern int FUN_000e31ec(StateCtx *);
extern int FUN_00124158(Obj *);
extern int FUN_00146eb4(Court *, int *);

void FUN_0008b34c(Scene *self)
{
    int limit = DAT_00378468;
    int clamp = DAT_003751d4->byte8b.st1 == 0;
    FUN_0008c1d0(self);
    switch (self->unk44) {
    case 0:
        self->unk48 = 0;
        if (DAT_003e19f8 != 0) {
            self->timer = TIMER_START;
            self->unk68 = 0;
        }
        self->unk44++;
        break;
    case 1:
        if (FUN_000e3144(DAT_003e1e84) != 0) {
            FUN_0008c400(self);
            if (FUN_0008c498(self) != 0)
                self->unk44++;
        } else {
            self->unk44++;
        }
        break;
    case 2: {
        int overrideLimit = DAT_0037846c;
        if (DAT_003e95e0 != 0) {
            if (FUN_00146eb4(DAT_003e95e0, &overrideLimit) != 0 && !clamp)
                limit = overrideLimit;
        }
        int count = self->unk48;
        int elapsed = count + 1;
        self->unk48 = elapsed;
        if (elapsed >= limit && (self->banner == 0 || FUN_00124158(self->banner) != 0)) {
            FUN_00089ab4(DAT_00378470, self->unk48, clamp ? &DAT_00378488 : &DAT_00378490);
            if (FUN_000e31ec(DAT_003e1e84) != 0 || DAT_003e1e84->unk5d != 0) {
                if (FUN_0008bdec(self, 1) == 0)
                    self->unk44++;
            } else {
                if (FUN_0008bdec(self, 1) == 0)
                    self->next = STATE_6;
            }
        }
        break;
    }
    case 3:
        FUN_0008c400(self);
        if (FUN_0008c498(self) == 0)
            break;
        self->next = STATE_4;
        break;
    }
}
