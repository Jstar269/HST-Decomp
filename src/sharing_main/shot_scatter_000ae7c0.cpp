/* HSTMATCH module=hstp_trans_main.prx start=0x000ae7c0 end=0x000aea60 symbol=FUN_000ae7c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#pragma inline_depth(8)
struct Vec4;
extern "C" {
extern const char DAT_0037a6cc[];
extern const char DAT_0037a8b8[];
extern const char DAT_0037a704[];
void FUN_00097e3c(const char *, ...);
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224c0(Vec4 *out, const Vec4 *a, float scale);
void FUN_00022540(Vec4 *out, const Vec4 *a);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, txt, DAT_0037a704, line); for (;;) {} } } while (0)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator-(const Vec4 &b) const { Vec4 r; FUN_0002245c(&r, this, &b); return r; }
    Vec4 operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
    void operator+=(const Vec4 &b) { FUN_00022440(this, this, &b); }
    void Normalize() { FUN_00022540(this, this); w = 0.0f; }
};
struct Player {
    char pad000[0x4b0];
    float shake[4];         /* 0x4b0 */
    float unk4c0;           /* 0x4c0 */
};
extern "C" {
extern float DAT_003ea5a0;
extern float DAT_003ea5a4;
extern float DAT_003ea5a8;
unsigned int FUN_0001342c();
float FUN_000b01d8(Player *self, float *low, float *high, float *min, float *max, int kind, int arg6, const Vec4 *target);
float FUN_000b0d78(Player *self, int kind, int arg2, int arg3, int arg4, int arg5);
float FUN_000b1358(Player *self, float value);
}
static inline float RandomSigned() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }

extern "C" Vec4 FUN_000ae7c0(Player *self, const Vec4 *target, const Vec4 *from, int kind, int keep)
{
    float low, high, min, max;
    Vec4 total(0.0f, 0.0f, 0.0f, 0.0f);
    float power = 0.0f;
    switch (kind) {
    default:
        HST_ASSERT(false, DAT_0037a8b8, 9404);
        break;
    case 0:
        power = 0.01f * DAT_003ea5a0;
        break;
    case 1:
        power = 0.01f * DAT_003ea5a4;
        break;
    case 2:
        power = 0.01f * DAT_003ea5a8;
        break;
    }
    power *= FUN_000b1358(self, FUN_000b0d78(self, kind, 1, 0, 1, 0));
    float ratio = FUN_000b01d8(self, &low, &high, &min, &max, kind, 1, target);
    power *= ratio;
    if (ratio != 0.0f) {
        Vec4 side = *from - *target;
        Vec4 direction(side.x, 0.0f, side.z, 0.0f);
        direction.Normalize();
        total += direction * power * RandomSigned();
    }
    if (keep) {
        self->shake[0] = 0.0f;
        self->shake[1] = 0.0f;
        self->shake[2] = 0.0f;
        self->shake[3] = 0.0f;
        self->unk4c0 = 0.0f;
        if (power > 0.0f)
            self->unk4c0 = power;
        else if (power < 0.0f)
            self->shake[3] = power;
    }
    return total;
}
