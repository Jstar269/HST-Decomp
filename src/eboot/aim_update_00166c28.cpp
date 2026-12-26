/* HSTMATCH module=EBOOT.BIN start=0x00166c28 end=0x00166ec0 symbol=FUN_00166c28 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6, from the draft target_interpolation_00166c28.cpp); exact match verified; names and types await human review. */
/* Aim point between the start position and the goal, and the angles from it to the goal and to the ball; the blend
   factor is dropped when the target moves away. */
#pragma inline_depth(8)
extern "C" {
struct Vec4;
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022498(float s, Vec4 *out, const Vec4 *a);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
float FUN_00022e44(float x);
float FUN_00169f08(const Vec4 *a, const Vec4 *b);
float FUN_00169f24(const Vec4 *a, const Vec4 *b);
}

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator-(const Vec4 &b) const {
        Vec4 r;
        FUN_00022434(&r, this, &b);
        return r;
    }
    Vec4 operator+(const Vec4 &b) const {
        Vec4 r;
        FUN_00022418(&r, this, &b);
        return r;
    }
    Vec4 operator*(float s) const {
        Vec4 r;
        FUN_00022498(s, &r, this);
        return r;
    }
} __attribute__((aligned(16)));

static inline float Length(const Vec4 &v)
{
    return FUN_00022e44(FUN_000224d8(&v, &v));
}

struct Aim {
    Vec4 from;                /* 0x00 */
    Vec4 last;                /* 0x10 */
    Vec4 ball;                /* 0x20 */
    char pad30[0x3c - 0x30];
    float blend;              /* 0x3c */
    char pad40[0x70 - 0x40];
    Vec4 point;               /* 0x70 */
    Vec4 goal;                /* 0x80 */
    float goalYaw;            /* 0x90 */
    float goalPitch;          /* 0x94 */
    float ballYaw;            /* 0x98 */
    float ballPitch;          /* 0x9c */
    float step;               /* 0xa0 */
};

extern "C" void FUN_00166c28(Aim *self)
{
    if (Length(self->ball - self->last) > Length(self->ball - (self->from - (self->last - self->from)))) {
        if (self->blend > 0.0f)
            self->blend = 0.0f;
    }
    if (self->blend > 1.0f)
        self->blend = 1.0f;
    if (self->blend < 0.0f)
        self->blend = 0.0f;
    self->point = self->from + (self->goal - self->from) * self->blend;
    self->goalYaw = FUN_00169f08(&self->point, &self->goal);
    self->goalPitch = FUN_00169f24(&self->point, &self->goal);
    self->ballYaw = FUN_00169f08(&self->point, &self->ball);
    self->ballPitch = FUN_00169f24(&self->point, &self->ball);
    self->step = Length(self->from - self->last);
}
