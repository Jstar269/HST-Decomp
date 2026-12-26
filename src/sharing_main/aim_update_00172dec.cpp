/* HSTMATCH module=hstp_trans_main.prx start=0x00172dec end=0x00173084 symbol=FUN_00172dec lang=c++ */
/* Clone of src/eboot/aim_update_00166c28.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (lane agy1224s14, Claude Opus 5.6, from the draft target_interpolation_00172dec.cpp); exact match verified; names and types await human review. */
/* Aim point between the start position and the goal, and the angles from it to the goal and to the ball; the blend
   factor is dropped when the target moves away. */
#pragma inline_depth(8)
extern "C" {
struct Vec4;
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224c0(float s, Vec4 *out, const Vec4 *a);
float FUN_00022500(const Vec4 *a, const Vec4 *b);
float FUN_00022e6c(float x);
float FUN_001760cc(const Vec4 *a, const Vec4 *b);
float FUN_001760e8(const Vec4 *a, const Vec4 *b);
}

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator-(const Vec4 &b) const {
        Vec4 r;
        FUN_0002245c(&r, this, &b);
        return r;
    }
    Vec4 operator+(const Vec4 &b) const {
        Vec4 r;
        FUN_00022440(&r, this, &b);
        return r;
    }
    Vec4 operator*(float s) const {
        Vec4 r;
        FUN_000224c0(s, &r, this);
        return r;
    }
} __attribute__((aligned(16)));

static inline float Length(const Vec4 &v)
{
    return FUN_00022e6c(FUN_00022500(&v, &v));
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

extern "C" void FUN_00172dec(Aim *self)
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
    self->goalYaw = FUN_001760cc(&self->point, &self->goal);
    self->goalPitch = FUN_001760e8(&self->point, &self->goal);
    self->ballYaw = FUN_001760cc(&self->point, &self->ball);
    self->ballPitch = FUN_001760e8(&self->point, &self->ball);
    self->step = Length(self->from - self->last);
}
