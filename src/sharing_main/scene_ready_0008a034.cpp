/* HSTMATCH module=hstp_trans_main.prx start=0x0008a034 end=0x0008a144 symbol=FUN_0008a034 lang=c++ */
/* Clone of src/eboot/scene_ready_000888dc.cpp: addresses substituted; exact match verified; MATCH-PENDING matching idiom: a comparison result inverted with an exclusive or; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; MATCH-PENDING matching idiom: a comparison result inverted with an exclusive or; names and types await human review. */
/* Whether the scene may go on: nothing blocks it in its current state and its timer has run down. */
#include "hst/scene.h"
#include "hst/rule_obj.h"

extern "C" {
extern unsigned char DAT_003e19f8;
extern void *DAT_003e1f60;
extern RuleObj *DAT_003e1e84;

int FUN_00100ef4(void *);
int FUN_00123394(void *);
int FUN_000e3144(RuleObj *);
}

static inline unsigned char Ready(Scene *self)
{
    unsigned char r = 0;
    if (DAT_003e19f8 != 0 && FUN_00100ef4(DAT_003e1f60) != 0)
        return 0;
    if (!self->unk4c) {
        switch (self->state) {
        case 5:
        case 7:
            r = FUN_00123394(self->unk9c) >= 0;
            break;
        case 6: {
            int b = FUN_00123394(self->unk9c) >= 0;
            if (b) {
                b = (FUN_000e3144(DAT_003e1e84) != 0) ^ 1;
            }
            r = b;
            break;
        }
        }
    }
    return r;
}

extern "C" unsigned char FUN_0008a034(Scene *self) {
    if (DAT_003e19f8 != 0 && self->timer <= 0) {
        return false;
    }
    unsigned char ready = Ready(self);
    if (ready)
        ready = !self->unk59;
    return ready;
}
