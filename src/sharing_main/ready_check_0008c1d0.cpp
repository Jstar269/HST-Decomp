/* HSTMATCH module=hstp_trans_main.prx start=0x0008c1d0 end=0x0008c348 symbol=FUN_0008c1d0 lang=c++ */
/* Reconstruction by an AI agent: port of ready_check_0008ab10.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; MATCH-PENDING matching idiom: `(x != 0) ^ 1` for the negated callee result, an int `go` assigned on both paths; names and types await human review. */
#include "hst/scene.h"
#include "hst/pad_state.h"

extern "C" {
extern unsigned char DAT_003e19f8;
extern void *DAT_003e1f60;
extern void *DAT_003e1e84;
extern PadState *DAT_003751d4;
extern int FUN_00100ef4(void *p);
extern int FUN_00123394(Obj *p);
extern int FUN_000e3144(void *p);
}

static inline unsigned char Ready(Scene *self)
{
    unsigned char r = 0;
    if (DAT_003e19f8 != 0 && FUN_00100ef4(DAT_003e1f60) != 0)
        return 0;
    if (self->unk4c == 0) {
        switch (self->state) {
        case 5:
        case 7:
            r = FUN_00123394(self->unk9c) >= 0;
            break;
        case 6: {
            int b = FUN_00123394(self->unk9c) >= 0;
            if (b)
                b = (FUN_000e3144(DAT_003e1e84) != 0) ^ 1;
            r = b;
            break;
        }
        }
    }
    return r;
}

extern "C" void FUN_0008c1d0(Scene *self)
{
    int go;
    if (DAT_003e19f8 != 0 && self->timer <= 0) {
        go = 0;
    } else {
        unsigned char cond = Ready(self);
        if (cond)
            cond = !self->unk59;
        go = cond;
    }
    if (go) {
        if (DAT_003751d4->byte8b.st3 == 0) {
            self->unk59 = 1;
        }
        if (self->state == 7) {
            if (DAT_003751d4->byte8b.st0 == 0) {
                self->unk59 = 1;
            }
        }
    }
}
