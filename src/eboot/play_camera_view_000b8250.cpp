/* HSTMATCH module=EBOOT.BIN start=0x000b8250 end=0x000b8e2c symbol=FUN_000b8250 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* View matrix of the camera behind the player: follows the player and the ball, tilts and pulls back when either is near the base line, moves sideways towards a wide ball, and puts the camera on the player's own half. */
#pragma inline_depth(8)

#define MODE_BEHIND 0
#define MODE_BEHIND_FAR 1
#define MODE_REPLAY 2
#define MODE_COUNT 3
#define DEGREE 0.017453292f
#define NET_Z (7.0f * 0.9144f)

/* Settings of one mode: at rest, near the net, unknown, while the side changes. */
#define PARAM_REST 0
#define PARAM_NET 1
#define PARAM_SWAP 3
#define PARAM_COUNT 4

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 &operator=(const Vec4 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
    void Scale(const Vec4 &s);
};

struct CameraParam {
    float height;                       /* 0x00 */
    float pitch;                        /* 0x04 degrees */
    float distance;                     /* 0x08 */
    float fov;                          /* 0x0c */
    float side_limit;                   /* 0x10 the player's x before the camera follows */
    float side_rate;                    /* 0x14 */
    CameraParam() {}
    CameraParam(float a, float b, float c, float d, float e, float f) : height(a), pitch(b), distance(c), fov(d), side_limit(e), side_rate(f) {}
    CameraParam &operator=(const CameraParam &o)
    {
        height = o.height;
        pitch = o.pitch;
        distance = o.distance;
        fov = o.fov;
        side_limit = o.side_limit;
        side_rate = o.side_rate;
        return *this;
    }
};

struct ModelSet;

struct Player {
    char pad000[0x580];
    Vec4 pos;                           /* 0x580 */
    char pad590[0x10];
    Vec4 side;                          /* 0x5a0 1 or -1 per axis: the half of the court */
    char pad5b0[0xc];
    ModelSet *model;                    /* 0x5bc */
    Vec4 Side() const { return side; }
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;                           /* 0x010 */
    char pad020[0x22c - 0x20];
    int state;                          /* 0x22c */
    Vec4 Position() const { return pos; }
};

struct Game {
    char pad00[0x88];
    Ball *ball;                         /* 0x88 */
};

struct Pad {
    char pad0000[0x1428];
    float unk1428;                      /* 0x1428 */
};

struct PlayCamera {
    char pad00[0x3c];
    unsigned char hold;                 /* 0x3c use the stored target */
    unsigned char keep;                 /* 0x3d store the target */
    char pad3e[0x50 - 0x3e];
    Vec4 target;                        /* 0x50 */
    char pad60[4];
    int mode;                           /* 0x64 */
    char pad68[8];
    float blend;                        /* 0x70 */
    float swap;                         /* 0x74 1 to 0 after the players changed sides */
    float unk78;
    CameraParam param[MODE_COUNT];      /* 0x7c */
};

extern Game *DAT_003386b0;
extern Pad *DAT_003402a0;
extern float DAT_00338ab4;
extern const Mat4 DAT_002bc410;
extern const CameraParam DAT_002d4848[MODE_COUNT][PARAM_COUNT];
extern const float DAT_002d4968, DAT_002d4994, DAT_002d4998;
extern float DAT_002d499c, DAT_002d49a0, DAT_002d49a4, DAT_002d49a8, DAT_002d49ac, DAT_002d49b0, DAT_002d49b4, DAT_002d49b8, DAT_002d49bc;
extern float DAT_002d49c0, DAT_002d49c4;
extern float DAT_002d49c8, DAT_002d49cc, DAT_002d49d0;

extern "C" {
float fabsf(float);
Player *FUN_0008882c(Game *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000b9d2c(PlayCamera *, float);
const Vec4 *FUN_00093838(ModelSet *);
void FUN_0004d2d4(Mat4 *, const Mat4 *, float);
void FUN_0004d280(Mat4 *, const Mat4 *, float);
}

inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline Vec4 operator*(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022450(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022418(&a, &a, &b); return a; }
inline Vec4 &operator*=(Vec4 &a, const Vec4 &b) { FUN_00022450(&a, &a, &b); return a; }
inline void Mat4::Scale(const Vec4 &s)
{
    r0 *= s;
    r1 *= s;
    r2 *= s;
    r3 *= s;
}
static inline float Abs(float v) { return fabsf(v); }
static inline int Sign(const float &v) { return v < 0.0f ? -1 : 1; }
static inline const float &Min(const float &a, const float &b) { return b < a ? b : a; }
static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline float Clamp(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

static inline CameraParam Lerp(const CameraParam &a, const CameraParam &b, float t)
{
    CameraParam r;
    r.height = Lerp(a.height, b.height, t);
    r.pitch = Lerp(a.pitch, b.pitch, t);
    r.distance = Lerp(a.distance, b.distance, t);
    r.fov = Lerp(a.fov, b.fov, t);
    r.side_limit = Lerp(a.side_limit, b.side_limit, t);
    r.side_rate = Lerp(a.side_rate, b.side_rate, t);
    return r;
}

extern "C" Mat4 FUN_000b8250(PlayCamera *self)
{
    Mat4 m;
    Player *player = FUN_0008882c(DAT_003386b0);
    Vec4 target(0.0f, 0.0f, 0.0f, 1.0f);
    int hold = self->hold, keep = self->keep;
    if (hold && keep) {
        target = self->target;
    } else {
        target = DAT_003386b0->ball->Position() * player->side.z;
        if (keep) {
            if (Abs(target.z) < Abs(self->target.z))
                target.z = self->target.z;
            self->target = target;
        }
    }

    Vec4 eye(0.0f, 0.0f, 0.0f, 1.0f);
    if (self->swap > 0.0f) {
        if (DAT_003386b0->ball->state == 4) {
            float step = self->swap * DAT_002d4968;
            step = Max(step, DAT_002d4994);
            self->swap -= step;
            self->swap = Max(DAT_002d4998, self->swap);
        }
        self->param[self->mode] = Lerp(DAT_002d4848[self->mode][PARAM_REST], DAT_002d4848[self->mode][PARAM_SWAP], self->swap);
    } else {
        self->param[self->mode] = DAT_002d4848[self->mode][PARAM_REST];
    }

    switch (self->mode) {
    case MODE_BEHIND:
    case MODE_BEHIND_FAR: {
        Vec4 pos = player->pos;
        float scale, side = player->side.z;
        if (pos.z < 0.0f)
            pos.z = Min(pos.z, target.z);
        else
            pos.z = Max(pos.z, target.z);
        scale = -DAT_002d49b4 + DAT_003402a0->unk1428 / 22.0f * (1.0f + DAT_002d49b4);
        float margin = DAT_002d49bc, base = DAT_002d49b8;
        bool ball_far = target.z + margin >= base;
        bool player_far = pos.z < 0.0f ? pos.z < DAT_002d499c : pos.z > -DAT_002d499c;
        if (player_far && !ball_far) {
            self->blend = FUN_000b9d2c(self, -(pos.z - DAT_002d499c) / DAT_002d49a0);
            eye.z -= side * (self->blend * (DAT_002d49a8 * scale));
            self->param[self->mode].pitch -= self->blend * (DAT_002d49b0 * scale);
        } else {
            float z = target.z - margin;
            pos.z = Min(pos.z, z);
            self->blend = Clamp(1.0f - (-pos.z - NET_Z) / (-DAT_002d499c - NET_Z), DAT_002d49c0, DAT_002d49c4);
            self->param[self->mode] = Lerp(self->param[self->mode], DAT_002d4848[self->mode][PARAM_NET], self->blend);
            z = target.z + margin;
            if (ball_far) {
                self->blend = FUN_000b9d2c(self, (z - base) / DAT_002d49a0);
                eye.z += side * (DAT_002d49a4 * self->blend);
                self->param[self->mode].pitch += DAT_002d49ac * self->blend;
            }
        }
        Vec4 move(0.0f, 0.0f, 0.0f, 0.0f);
        if (Abs(pos.x) > self->param[self->mode].side_limit) {
            move.x = pos.x - self->param[self->mode].side_limit * Sign(pos.x);
            move.x *= self->param[self->mode].side_rate;
        }
        eye += move * player->Side();
        float wide = target.x - eye.x;
        if (wide > DAT_002d49c8) {
            eye.x += side * (DAT_002d49d0 * ((DAT_002d49cc - DAT_002d49c8) * FUN_000b9d2c(self, (wide - DAT_002d49c8) / (DAT_002d49cc - DAT_002d49c8))));
        } else if (wide < -DAT_002d49c8) {
            eye.x += side * (-DAT_002d49d0 * ((DAT_002d49cc - DAT_002d49c8) * FUN_000b9d2c(self, (-wide - DAT_002d49c8) / (DAT_002d49cc - DAT_002d49c8))));
        }
        break;
    }
    case MODE_REPLAY:
        if (player) {
            eye = *FUN_00093838(player->model);
            self->param[self->mode] = DAT_002d4848[MODE_REPLAY][PARAM_REST];
        }
        break;
    }

    eye.y += self->param[self->mode].height;
    m = DAT_002bc410;
    if (player) {
        Vec4 half = player->Side();
        m.Scale(half);
    }
    if (DAT_00338ab4 != 0.0f)
        FUN_0004d2d4(&m, &m, DEGREE * DAT_00338ab4);
    FUN_0004d280(&m, &m, DEGREE * -self->param[self->mode].pitch);
    m.r3 = eye - m.r2 * self->param[self->mode].distance;
    return m;
}
