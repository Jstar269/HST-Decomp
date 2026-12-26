/* HSTMATCH module=EBOOT.BIN start=0x000abdcc end=0x000ac04c symbol=FUN_000abdcc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane dsn8); exact match verified; names and types await human review. */
/* Returns the random sideways offset for a shot of the given kind and, when keep is set, notes its strength on the
   player. */
struct Vec4;
extern "C" {
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022498(Vec4 *out, const Vec4 *a, float scale);
void FUN_00022518(Vec4 *out, const Vec4 *a);
}
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator-(const Vec4 &b) const { Vec4 r; FUN_00022434(&r, this, &b); return r; }
    Vec4 operator*(float s) const { Vec4 r; FUN_00022498(&r, this, s); return r; }
    void operator+=(const Vec4 &b) { FUN_00022418(this, this, &b); }
    void Normalize() { FUN_00022518(this, this); w = 0.0f; }
};
struct Player {
    char pad000[0x4b0];
    float shake[4];         /* 0x4b0 */
    float unk4c0;           /* 0x4c0 */
};
extern "C" {
extern float DAT_00341260;
extern float DAT_00341264;
extern float DAT_00341268;
unsigned int FUN_0001342c();
float FUN_000ad6a0(Player *self, float *low, float *high, float *min, float *max, int kind, int arg6, const Vec4 *target);
float FUN_000ae050(Player *self, int kind, int arg2, int arg3, int arg4, int arg5);
float FUN_000ae574(Player *self, float value);
}
static inline float RandomSigned() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }

extern "C" Vec4 FUN_000abdcc(Player *self, const Vec4 *target, const Vec4 *from, int kind, int keep)
{
    float low, high, min, max;
    Vec4 total(0.0f, 0.0f, 0.0f, 0.0f);
    float power = 0.0f;
    switch (kind) {
    case 0:
        power = 0.01f * DAT_00341260;
        break;
    case 1:
        power = 0.01f * DAT_00341264;
        break;
    case 2:
        power = 0.01f * DAT_00341268;
        break;
    }
    power *= FUN_000ae574(self, FUN_000ae050(self, kind, 1, 0, 1, 0));
    float ratio = FUN_000ad6a0(self, &low, &high, &min, &max, kind, 1, target);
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
