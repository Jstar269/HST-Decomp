/* HSTMATCH module=hstp_trans_main.prx start=0x0008ba68 end=0x0008bcf4 symbol=FUN_0008ba68 bss=0x003e19f4 lang=c++ */
/* Reconstruction by an AI agent: port of object_state_update_0008a3a8.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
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

extern unsigned char DAT_003e19f8;
extern const int DAT_003784b4;
extern const int DAT_003784b8;
extern const int DAT_003784b0;
extern const int DAT_003784bc;
extern SceneHudTimer *DAT_003daec4;
extern SceneHudTimer *DAT_003daec8;
extern PadState *DAT_003751d4;
extern void *DAT_003f3470;

extern "C" void FUN_000647e0(SceneHudTimer *, int, float);
extern "C" void FUN_0001f4a0(Scene *, int, int, int);
extern "C" void FUN_000648f4(SceneHudTimer *, int, float);
extern "C" int FUN_001fad84(void *);
extern "C" int FUN_001fad68(void *);
extern "C" void FUN_0008c400(Scene *);
extern "C" int FUN_0008c498(Scene *);
extern "C" void FUN_001faf20(void *);
extern "C" void FUN_00064bcc(SceneHudTimer *, int, float, float);

extern "C" void FUN_0008ba68(Scene *self)
{
    static int elapsed;

    switch (self->unk44) {
    case 0:
        elapsed = 0;
        self->unk48 = 0;
        self->unk44++;
        // fallthrough
    case 1:
        if (elapsed >= DAT_003784b4) {
            FUN_000647e0(DAT_003daec4, HUD_CHANNEL, HUD_LEVEL);
            self->unk44++;
        }
        break;
    case 2:
        if (DAT_003daec4->time == 0.0f) {
            FUN_0001f4a0(self, TRANSITION, 0, 0);
            self->unk44++;
        }
        break;
    case 3:
        FUN_000648f4(DAT_003daec4, HUD_CHANNEL, HUD_LEVEL);
        self->unk44++;
        break;
    case 4:
    default:
        break;
    }

    if (DAT_003e19f8 != 0 && self->timer > 0) {
        self->timer--;
    }

    elapsed = min(elapsed + 1, DAT_003784b8);

    if (!FUN_001fad84(DAT_003f3470)) {
        if ((self->unk48 >= DAT_003784b0 && DAT_003751d4->byte8b.st1 == 0 && FUN_001fad68(DAT_003f3470))
            || (DAT_003e19f8 != 0 && self->timer <= 0)) {
            self->unk48 = -1;
        }
    }

    if (self->unk48 >= 0) {
        self->unk48 = min(self->unk48 + 1, DAT_003784bc);
    } else {
        FUN_0008c400(self);
        if (FUN_0008c498(self)) {
            FUN_001faf20(DAT_003f3470);
            self->next = NEXT_STATE;
            FUN_00064bcc(DAT_003daec8, HUD_CHANNEL, HUD_LEVEL, -1.0f);
        }
    }
}
