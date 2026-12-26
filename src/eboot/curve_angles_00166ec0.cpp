/* HSTMATCH module=EBOOT.BIN start=0x00166ec0 end=0x001672a4 symbol=FUN_00166ec0 lang=c++ */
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
extern float DAT_002e0400;
extern float DAT_002e0404;
extern float DAT_002e03fc;
extern float DAT_002e0408;
extern float DAT_002e040c;
extern float DAT_002e0410;
extern float DAT_002e0414;
void FUN_00168388(Curve *c);
void FUN_001683b0(Curve *c, int n);
float FUN_0016aafc(float a, float b);
void FUN_001683f0(Curve *c, float *a, float *b, float *k);
float FUN_00168430(Curve *c, float *p0, float *p1, float *k);
}

/* Limit angle scaled by the current rate and a tuning constant. */
static inline float ScaledLimit(float full, float rate, float k)
{
    return full * (rate * k);
}

extern "C" void FUN_00166ec0(Obj *self)
{
    Curve c;
    FUN_00168388(&c);
    float v = 57.29578f * FUN_0016aafc(self->f94, self->f9c);
    float lo = FUN_0016aafc(self->f94, self->f9c - 1.7453292e-05f);
    float hi = FUN_0016aafc(self->f94, self->f9c);
    if (lo > hi) {
        float lim = ScaledLimit(self->f40, self->f30, DAT_002e0400);
        if (v < lim) {
            self->f34 = self->f40;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f40, self->f30, DAT_002e0400);
            FUN_001683f0(&c, &t1, &t0, &DAT_002e0408);
            self->f34 = FUN_00168430(&c, &self->f40, &self->f50, &DAT_002e03fc);
        } else {
            self->f34 = self->f50;
        }
    } else {
        float lim = ScaledLimit(self->f44, self->f30, DAT_002e0400);
        if (v < lim) {
            self->f34 = self->f44;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f44, self->f30, DAT_002e0400);
            FUN_001683f0(&c, &t1, &t0, &DAT_002e040c);
            self->f34 = FUN_00168430(&c, &self->f44, &self->f54, &DAT_002e03fc);
        } else {
            self->f34 = self->f54;
        }
    }
    v = 57.29578f * FUN_0016aafc(self->f90, self->f98);
    lo = FUN_0016aafc(self->f90, self->f98 + 1.7453292e-05f);
    hi = FUN_0016aafc(self->f90, self->f98);
    if (lo < hi) {
        float lim = ScaledLimit(self->f48, self->f30, DAT_002e0404);
        if (v < lim) {
            self->f38 = self->f48;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f48, self->f30, DAT_002e0404);
            FUN_001683f0(&c, &t1, &t0, &DAT_002e0410);
            self->f38 = FUN_00168430(&c, &self->f48, &self->f58, &DAT_002e03fc);
        } else {
            self->f38 = self->f58;
        }
    } else {
        float lim = ScaledLimit(self->f4c, self->f30, DAT_002e0404);
        if (v < lim) {
            self->f38 = self->f4c;
        } else if (v < self->f60) {
            float t1;
            float t0 = self->f60 - lim;
            t1 = v - ScaledLimit(self->f4c, self->f30, DAT_002e0404);
            FUN_001683f0(&c, &t1, &t0, &DAT_002e0414);
            self->f38 = FUN_00168430(&c, &self->f4c, &self->f5c, &DAT_002e03fc);
        } else {
            self->f38 = self->f5c;
        }
    }
    if (self->fa4 == 0 && FUN_0016aafc(self->f90, self->f98) > 1.5707964f) {
        float a = FUN_0016aafc(self->f90, self->f98 + 1.7453292e-05f);
        float b = FUN_0016aafc(self->f90, self->f98);
        if (a > b)
            self->fa4 = 2;
        else
            self->fa4 = 1;
    }
    FUN_001683b0(&c, -1);
}
