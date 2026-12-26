/* HSTMATCH module=hstp_trans_main.prx start=0x000f6e24 end=0x000f6ee8 symbol=FUN_000f6e24 lang=c++ */
/* Clone of src/eboot/update_val_000f175c.cpp (hstclone.py tag a1224c): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/fade_pane.h"

enum { HOLD_UPDATES = 20 };

struct HudValuePane {
    char pad0[0x54];
    FadeNode *side[2];
    char pad5c[0xac - 0x5c];
    int count;
    float alpha;

    float GetAlpha() const { return alpha; }
};

extern "C" float fabsf(float);
extern "C" void FUN_00108dac(HudValuePane *);
extern "C" void FUN_00108a2c(HudValuePane *);

static inline float approach(float current, float target, float scale, float limit)
{
    float diff = target - current;
    if (fabsf(diff) >= limit)
        current = current + scale * diff;
    else
        current = target;
    return current;
}

/* Both sides share a fade. Keep updating on the tick that takes the value to zero. */
extern "C" void FUN_000f6e24(HudValuePane *obj)
{
    float oldAlpha = obj->GetAlpha();
    if (obj->count >= HOLD_UPDATES) {
        obj->alpha = approach(oldAlpha, 0.0f, 0.3f, 0.01f);
    }
    float newAlpha = obj->GetAlpha();
    obj->side[0]->alpha = newAlpha;
    obj->side[1]->alpha = newAlpha;
    if (oldAlpha > 0.0f || obj->GetAlpha() > 0.0f) {
        FUN_00108dac(obj);
    }
    FUN_00108a2c(obj);
    obj->count++;
}
