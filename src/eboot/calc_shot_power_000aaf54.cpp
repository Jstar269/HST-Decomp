/* HSTMATCH module=EBOOT.BIN start=0x000aaf54 end=0x000ab044 symbol=FUN_000aaf54 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the character reach and interpolation fields; exact match verified; names and types await human review. */
/* Normalizes param_1, clamps via inline Clamp between DAT_002d46b0 and DAT_002d46b4, lerps between fields 324 and 320 from FUN_000b3c68, and scales by -0.01 * field_24 * 0.01. */

#include "hst/stat_calc.h"

extern float DAT_002d46b0;
extern float DAT_002d46b4;

extern "C" {
float fabsf(float);
StatRec *FUN_000b3c68(void *param);

inline float Clamp(const float &v, const float &lo, const float &hi) {
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

float FUN_000aaf54(float param_1, void *param_2) {
    float norm = fabsf((param_1 - -2.0f) / -4.4007998f);
    float t = Clamp(norm, DAT_002d46b0, DAT_002d46b4);

    float *p1 = &FUN_000b3c68(param_2)->height140;
    StatRec *p2 = FUN_000b3c68(param_2);
    float f0 = *p1;
    float f1 = p2->height144;
    float lerp = f1 + t * (f0 - f1);

    StatRec *p3 = FUN_000b3c68(param_2);
    float s = p3->standReach;

    return (0.01f * lerp) * (-(0.01f * s));
}
}
