/* HSTMATCH module=EBOOT.BIN start=0x000888dc end=0x000889ec symbol=FUN_000888dc lang=c++ */
/* Near miss: the predicate result type conflicts with an existing declaration. */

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
                b = FUN_000def58(DAT_00338b44) == 0;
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
// 2026-12-05: 68/68 words, two differ at +0xd4: the natural == 0
// comparison emits xor/sltiu instead of retail's sltu/xori. Ready helper
// follows the matching implementation at 0x0008ab10. Int callee return
// conflicts with the u8 declaration in round_half_000def58.c. The byte-exact
// inversion probe is in scene_ready_pending_000888dc.cpp, not installable.
// near miss from lane terraflex-20261205 (unreviewed)
