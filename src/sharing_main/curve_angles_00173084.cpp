/* HSTMATCH module=hstp_trans_main.prx start=0x00173084 end=0x00173468 symbol=FUN_00173084 lang=c++ */
/* Clone of src/eboot/curve_angles_00166ec0.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14); exact match verified; names and types await human review. */
struct Curve {
    char pad[20];
};

struct Obj {
    char pad0[0x30];
    float f30;
    float f34;
    float f38;
    char pad3c[4];
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    char pad64[0x90 - 0x64];
    float f90;
    float f94;
    float f98;
    float f9c;
    int fa0;
    int fa4;
};

extern "C" {
extern float DAT_003879bc;
extern float DAT_003879c0;
extern float DAT_003879b8;
extern float DAT_003879c4;
extern float DAT_003879c8;
extern float DAT_003879cc;
extern float DAT_003879d0;
void FUN_0017454c(Curve *c);
void FUN_00174574(Curve *c, int n);
float FUN_00176cc0(float a, float b);
void FUN_001745b4(Curve *c, float *a, float *b, float *k);
float FUN_001745f4(Curve *c, float *p0, float *p1, float *k);
}

/* Limit angle scaled by the current rate and a tuning constant. */
static inline float ScaledLimit(float full, float rate, float k)
{
    return full * (rate * k);
}

extern "C" void FUN_00173084(Obj *self)
{
    Curve c;
    FUN_0017454c(&c);
    float v = 57.29578f * FUN_00176cc0(self->f94, self->f9c);
    float lo = FUN_00176cc0(self->f94, self->f9c - 1.7453292e-05f);
    float hi = FUN_00176cc0(self->f94, self->f9c);
    if (lo > hi) {
        float lim = ScaledLimit(self->f40, self->f30, DAT_003879bc);
        if (v < lim) {
            self->f34 = self->f40;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f40, self->f30, DAT_003879bc);
            FUN_001745b4(&c, &t1, &t0, &DAT_003879c4);
            self->f34 = FUN_001745f4(&c, &self->f40, &self->f50, &DAT_003879b8);
        } else {
            self->f34 = self->f50;
        }
    } else {
        float lim = ScaledLimit(self->f44, self->f30, DAT_003879bc);
        if (v < lim) {
            self->f34 = self->f44;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f44, self->f30, DAT_003879bc);
            FUN_001745b4(&c, &t1, &t0, &DAT_003879c8);
            self->f34 = FUN_001745f4(&c, &self->f44, &self->f54, &DAT_003879b8);
        } else {
            self->f34 = self->f54;
        }
    }
    v = 57.29578f * FUN_00176cc0(self->f90, self->f98);
    lo = FUN_00176cc0(self->f90, self->f98 + 1.7453292e-05f);
    hi = FUN_00176cc0(self->f90, self->f98);
    if (lo < hi) {
        float lim = ScaledLimit(self->f48, self->f30, DAT_003879c0);
        if (v < lim) {
            self->f38 = self->f48;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f48, self->f30, DAT_003879c0);
            FUN_001745b4(&c, &t1, &t0, &DAT_003879cc);
            self->f38 = FUN_001745f4(&c, &self->f48, &self->f58, &DAT_003879b8);
        } else {
            self->f38 = self->f58;
        }
    } else {
        float lim = ScaledLimit(self->f4c, self->f30, DAT_003879c0);
        if (v < lim) {
            self->f38 = self->f4c;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f4c, self->f30, DAT_003879c0);
            FUN_001745b4(&c, &t1, &t0, &DAT_003879d0);
            self->f38 = FUN_001745f4(&c, &self->f4c, &self->f5c, &DAT_003879b8);
        } else {
            self->f38 = self->f5c;
        }
    }
    if (self->fa4 == 0 && FUN_00176cc0(self->f90, self->f98) > 1.5707964f) {
        float a = FUN_00176cc0(self->f90, self->f98 + 1.7453292e-05f);
        float b = FUN_00176cc0(self->f90, self->f98);
        if (a > b)
            self->fa4 = 2;
        else
            self->fa4 = 1;
    }
    FUN_00174574(&c, -1);
}
