/* HSTMATCH module=hstp_trans_main.prx start=0x000b01d8 end=0x000b072c symbol=FUN_000b01d8 lang=c++ */
/* Reconstruction by an AI agent: port of clamped_band_ratio_000ad6a0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" {
extern const char DAT_0037a6cc[], DAT_0037a8b8[], DAT_0037a704[];
extern const char DAT_0037ad60[], DAT_0037ad74[], DAT_0037ad9c[], DAT_0037adb0[], DAT_0037adc0[];
void FUN_00097e3c(const char *, ...);
extern float DAT_0037ad4c;
extern float DAT_0037ad50;
extern float DAT_0037ad54;
extern float DAT_0037ad58;
extern float DAT_0037ad5c;
extern float DAT_003ea53c;
extern float DAT_003ea540;
extern float DAT_003ea5ac;
extern float DAT_003ea5b0;
extern float DAT_003ea5b4;
extern float DAT_003ea5b8;
extern float DAT_003ea5bc;
extern float DAT_003ea5c0;
extern float DAT_003ea828;
extern float DAT_003ea82c;
extern float DAT_003ea830;
struct Ctx {
    char pad00[0x24];
    float f24;
    char pad28[0x14];
    float f3c;
};
struct Obj {
    char pad00[0x154];
    int f154;
};
struct Pt {
    float x;
    float y;
};
extern Ctx *FUN_000b6e80(void *obj);
extern float FUN_001706b0(Ctx *, int);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" float FUN_000b01d8(Obj *self, float *a, float *b, float *lo, float *hi, int kind, int mode, Pt *p)
{
    float scale = 1.0f;
    if (mode == 1 || mode == 2 || mode == 10) {
        *a = -(0.01f * FUN_000b6e80(self)->f24);
        *b = -(0.01f * FUN_000b6e80(self)->f3c);
    } else {
        *a = -0.0f;
        *b = -(0.01f * FUN_000b6e80(self)->f24);
    }
    if (mode == 1) {
        float w;
        float r = FUN_001706b0(FUN_000b6e80(self), self->f154);
        switch (kind) {
        case 0:
            w = (DAT_003ea5ac + DAT_003ea5b8 * r) * 0.01f;
            scale = DAT_003ea828 * 0.01f;
            break;
        case 1:
            w = (DAT_003ea5b0 + DAT_003ea5bc * r) * 0.01f;
            scale = DAT_003ea82c * 0.01f;
            break;
        case 2:
            w = (DAT_003ea5b4 + DAT_003ea5c0 * r) * 0.01f;
            scale = DAT_003ea830 * 0.01f;
            break;
        default:
            FUN_00097e3c(DAT_0037a6cc, DAT_0037a8b8, DAT_0037a704, 10113);
            for (;;) {}
        }
        if (!(w >= 0.0f)) {
            FUN_00097e3c(DAT_0037a6cc, DAT_0037ad60, DAT_0037a704, 10116);
            for (;;) {}
        }
        float m = *a + DAT_0037ad4c * (*b - *a);
        *lo = m + 0.5f * w;
        *hi = m - 0.5f * w;
        *lo = *lo > *a ? *a : *lo;
        *hi = *hi < *b ? *b : *hi;
    } else {
        float loRatio = DAT_003ea53c * 0.01f;
        float hiRatio = DAT_003ea540 * 0.01f;
        if (!(loRatio + hiRatio < 1.0f)) {
            FUN_00097e3c(DAT_0037a6cc, DAT_0037ad74, DAT_0037a704, 10130);
            for (;;) {}
        }
        *lo = *a + loRatio * (*b - *a);
        *hi = *b + hiRatio * (*a - *b);
        if (!(*lo >= *hi)) {
            FUN_00097e3c(DAT_0037a6cc, DAT_0037ad9c, DAT_0037a704, 10134);
            for (;;) {}
        }
    }
    float v = p->y;
    if (*lo >= v && v >= *hi)
        return 0.0f;
    if (!(scale > 0.0f)) {
        FUN_00097e3c(DAT_0037a6cc, DAT_0037adb0, DAT_0037a704, 10146);
        for (;;) {}
    }
    if (v <= *hi) {
        float ratio = (v - *hi) / (scale * (*b - *hi));
        if (!(ratio >= 0.0f)) {
            FUN_00097e3c(DAT_0037a6cc, DAT_0037adc0, DAT_0037a704, 10151);
            for (;;) {}
        }
        return Clamp(ratio, DAT_0037ad50, DAT_0037ad54);
    }
    float ratio = (v - *lo) / (scale * (*a - *lo));
    if (!(ratio >= 0.0f)) {
        FUN_00097e3c(DAT_0037a6cc, DAT_0037adc0, DAT_0037a704, 10158);
        for (;;) {}
    }
    float r = Clamp(ratio, DAT_0037ad58, DAT_0037ad5c);
    r *= -1.0f;
    return r;
}
