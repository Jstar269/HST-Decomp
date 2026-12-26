/* HSTMATCH module=EBOOT.BIN start=0x000888dc end=0x000889ec symbol=FUN_000888dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; MATCH-PENDING matching idiom: a comparison result inverted with an exclusive or; names and types await human review. */
/* Whether the scene may go on: nothing blocks it in its current state and its timer has run down. */
#include "hst/scene.h"
#include "hst/rule_obj.h"

extern "C" {
extern unsigned char DAT_003386b8;
extern void *DAT_00338c20;
extern RuleObj *DAT_00338b44;

int FUN_000fb7b8(void *);
int FUN_001181c0(void *);
int FUN_000def58(RuleObj *);
}

static inline unsigned char Ready(Scene *self)
{
    unsigned char r = 0;
    if (DAT_003386b8 != 0 && FUN_000fb7b8(DAT_00338c20) != 0)
        return 0;
    if (!self->unk4c) {
        switch (self->state) {
        case 5:
        case 7:
            r = FUN_001181c0(self->unk9c) >= 0;
            break;
        case 6: {
            int b = FUN_001181c0(self->unk9c) >= 0;
            if (b) {
                b = (FUN_000def58(DAT_00338b44) != 0) ^ 1;
            }
            r = b;
            break;
        }
        }
    }
    return r;
}

extern "C" unsigned char FUN_000888dc(Scene *self) {
    if (DAT_003386b8 != 0 && self->timer <= 0) {
        return false;
    }
    unsigned char ready = Ready(self);
    if (ready)
        ready = !self->unk59;
    return ready;
}
