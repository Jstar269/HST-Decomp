/* HSTMATCH module=EBOOT.BIN start=0x0008a3a8 end=0x0008a634 symbol=FUN_0008a3a8 bss=0x003386b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/pad_state.h"

enum { HUD_CHANNEL = 15, TRANSITION = 23, NEXT_STATE = 4 };
const float HUD_LEVEL = 65535.0f;

template <class T>
inline const T& min(const T& a, const T& b) {
    return b < a ? b : a;
}

struct SceneHudTimer {
    char pad[12];
    float time;
};

extern unsigned char DAT_003386b8;
extern const int DAT_002d2410;
extern const int DAT_002d2414;
extern const int DAT_002d240c;
extern const int DAT_002d2418;
extern SceneHudTimer *DAT_00331b84;
extern SceneHudTimer *DAT_00331b88;
extern PadState *DAT_002cfc8c;
extern void *DAT_0034a138;

extern "C" void FUN_0006391c(SceneHudTimer *, int, float);
extern "C" void FUN_0001f558(Scene *, int, int, int);
extern "C" void FUN_00063a30(SceneHudTimer *, int, float);
extern "C" int FUN_001eca14(void *);
extern "C" int FUN_001ec9f8(void *);
extern "C" void FUN_0008ad40(Scene *);
extern "C" int FUN_0008add8(Scene *);
extern "C" void FUN_001ecbb0(void *);
extern "C" void FUN_00063d08(SceneHudTimer *, int, float, float);

extern "C" void FUN_0008a3a8(Scene *self)
{
    /* The HUD timer advances separately from the scene counter, which becomes -1 on exit. */
    static int elapsed;

    switch (self->unk44) {
    case 0:
        elapsed = 0;
        self->unk48 = 0;
        self->unk44++;
        // fallthrough
    case 1:
        if (elapsed >= DAT_002d2410) {
            FUN_0006391c(DAT_00331b84, HUD_CHANNEL, HUD_LEVEL);
            self->unk44++;
        }
        break;
    case 2:
        if (DAT_00331b84->time == 0.0f) {
            FUN_0001f558(self, TRANSITION, 0, 0);
            self->unk44++;
        }
        break;
    case 3:
        FUN_00063a30(DAT_00331b84, HUD_CHANNEL, HUD_LEVEL);
        self->unk44++;
        break;
    case 4:
    default:
        break;
    }

    if (DAT_003386b8 != 0 && self->timer > 0) {
        self->timer--;
    }

    elapsed = min(elapsed + 1, DAT_002d2414);

    if (!FUN_001eca14(DAT_0034a138)) {
        if ((self->unk48 >= DAT_002d240c && DAT_002cfc8c->byte8b.st1 == 0 && FUN_001ec9f8(DAT_0034a138))
            || (DAT_003386b8 != 0 && self->timer <= 0)) {
            self->unk48 = -1;
        }
    }

    if (self->unk48 >= 0) {
        self->unk48 = min(self->unk48 + 1, DAT_002d2418);
    } else {
        FUN_0008ad40(self);
        if (FUN_0008add8(self)) {
            FUN_001ecbb0(DAT_0034a138);
            self->next = NEXT_STATE;
            FUN_00063d08(DAT_00331b88, HUD_CHANNEL, HUD_LEVEL, -1.0f);
        }
    }
}
