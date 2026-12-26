/* HSTMATCH module=hstp_trans_main.prx start=0x000c6270 end=0x000c6da0 symbol=FUN_000c6270 lang=c++ */
/* Reconstruction by an AI agent: port of body_step_000c2aa0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Moves a flying body by one tick: takes its place from the curve of the throw, tests the way against the world and, on a hit, works out how it bounces, slides or stops and starts a new curve from there. */
#pragma inline_depth(8)

#define NO_HIT 3.4028235e38f
#define TICK 0.033333335f       /* 1/30 s */
#define TICKS_PER_SECOND 30.0f
#define PI 3.1415927f

/* Body::state */
#define BODY_FLYING 0
#define BODY_BOUNCED 1
#define BODY_SLIDING 2
#define BODY_RESTING 3

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Triangle {
    Vec4 v[3];
    int type;
    int id;
};

struct RayHit {
    Vec4 point;                 /* 0x00 */
    Vec4 unk10;
    Vec4 normal;                /* 0x20 */
    float distance;             /* 0x30 part of the way, NO_HIT for none */
    float unk34;
    int surface;                /* 0x38 */
    int unk3c;
    int unk40;
    Triangle triangle;          /* 0x50 */
};

struct Ray {
    Vec4 origin;                /* 0x00 w is the radius */
    Vec4 way;                   /* 0x10 */
    Ray(const Vec4 &o, const Vec4 &w, float radius) : origin(o), way(w) { origin.w = radius; }
};

struct Random {
    unsigned seed;
    unsigned Next() { seed = seed * 0x343fd + 0x269ec3; return seed >> 16 & 0x7fff; }
    float Between(float lo, float hi) { return lo + (hi - lo) * ((1.0f / 32768.0f) * (float)Next()); }
};

struct World;

struct Body {
    virtual bool Trace(RayHit *hit, float *bounce, float *friction, float *back, const Ray *ray, World *world);
    int state;                  /* 0x004 */
    char pad008[8];
    Vec4 pos;                   /* 0x010 */
    Vec4 vel;                   /* 0x020 */
    Vec4 start;                 /* 0x030 where the curve started */
    Vec4 start_vel;             /* 0x040 */
    Mat4 to_world;              /* 0x050 from the frame of the throw */
    Mat4 to_throw;              /* 0x090 */
    Mat4 unkd0;                 /* 0x0d0 */
    float radius;               /* 0x110 */
    float drag;                 /* 0x114 */
    char pad118[4];
    float gravity;              /* 0x11c */
    float top_spin;             /* 0x120 */
    float side_spin;            /* 0x124 */
    float time;                 /* 0x128 since the curve started */
    float wind_x;               /* 0x12c */
    float wind_z;               /* 0x130 */
    Random random;              /* 0x134 */
    char pad138[8];
    RayHit hit;                 /* 0x140 */
    bool turned_back;           /* 0x1d0 */
    int hits;                   /* 0x1d4 */
};

extern "C" {
extern float DAT_003ea460;              /* mass */
extern signed char DAT_003e1e14;
extern Vec4 DAT_003e1e20;               /* zero */
extern float DAT_0037c424;              /* angles between which top spin starts to count */
extern float DAT_0037c428;
extern float DAT_0037c42c, DAT_0037c430;
extern float DAT_0037c434, DAT_0037c438;
extern const float DAT_0037c43c;              /* speed below which the body no longer bounces */
extern float DAT_003ea640;
extern float DAT_003ea63c;
float FUN_0000c838(float);              /* expf */
float FUN_0000c6f4(float, float);       /* atan2f */
float FUN_0000bc4c(float);              /* cosf */
float FUN_0000bf4c(float);              /* sinf */
float FUN_00022e6c(float);              /* sqrtf */
float FUN_00022500(const Vec4 *, const Vec4 *);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
bool FUN_000c6ef8(Body *, RayHit *, float *, float *, float *, const Ray *, World *);
Vec4 FUN_0004d78c(const RayHit &, const Ray &);
void FUN_000c6da0(Body *, const Vec4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator*(float s, const Vec4 &a) { return a * s; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }
inline Vec4 &operator-=(Vec4 &a, const Vec4 &b) { FUN_0002245c(&a, &a, &b); return a; }
inline Vec4 &operator*=(Vec4 &a, float s) { FUN_000224c0(&a, &a, s); return a; }
inline bool operator!=(const Vec4 &a, const Vec4 &b) { return a.x != b.x || a.y != b.y || a.z != b.z || a.w != b.w; }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_00022500(&a, &b); }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline void Normalize(Vec4 &v) { FUN_00022540(&v, &v); v.w = 0.0f; }

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

/* Place on one axis after a time, with a drag that grows with the speed and a steady push. */
static inline float Travel(float from, float speed, float push, float time, float k, float drag, float mass)
{
    return from + (speed + push) * (k * (1.0f - FUN_0000c838(time * (-mass / drag)))) - time * push;
}

static inline void Turn(Vec4 &v, float angle)
{
    float x = v.x;
    float z = v.z;
    v.x = x * FUN_0000bc4c(angle) - z * FUN_0000bf4c(angle);
    v.z = x * FUN_0000bf4c(angle) + z * FUN_0000bc4c(angle);
}

extern "C" void FUN_000c6270(Body *self, World *world, float friction_scale, float friction_bias)
{
    self->hit.distance = NO_HIT;
    self->hit.unk34 = 0.0f;
    self->hit.unk3c = 0;
    self->hit.unk40 = 0;
    self->turned_back = false;
    if (self->state == BODY_RESTING)
        return;

    float bounce, friction, back;
    self->time += TICK;
    Vec4 last = self->pos;
    float vx = self->start_vel.x, y = self->start.y, vy = self->start_vel.y, vz = self->start_vel.z;
    float t = self->time;
    float drag = self->drag;
    float push_y, k, push_x, mass;
    mass = DAT_003ea460;
    k = drag / mass;
    push_y = -(self->gravity + self->top_spin);
    push_y = push_y * k;
    push_x = self->side_spin * k + self->wind_x / mass;
    Vec4 place;
    place.x = Travel(0.0f, vx, push_x, t, k, drag, mass);
    place.y = y + (vy + push_y) * (k * (1.0f - FUN_0000c838(t * (-mass / drag)))) - push_y * t;
    float push_z = self->wind_z / mass;
    place.z = Travel(0.0f, vz, push_z, t, k, drag, mass);
    place.w = 1.0f;
    FUN_00022570(&self->pos, &self->to_world, &place);
    self->pos.x += self->start.x;
    self->pos.z += self->start.z;
    Vec4 vel = (self->pos - last) * TICKS_PER_SECOND;
    self->vel = vel;

    Ray ray(last, self->pos - last, self->radius);
    if (world)
        self->Trace(&self->hit, &bounce, &friction, &back, &ray, world);
    else
        FUN_000c6ef8(self, &self->hit, &bounce, &friction, &back, &ray, world);
    self->pos = FUN_0004d78c(self->hit, ray);

    if (NO_HIT != self->hit.distance) {
        friction = friction_bias + friction * friction_scale;
        Vec4 normal = self->hit.normal;
        Vec4 into;
        into = normal * Dot(vel, normal);
        into.w = 0.0f;
        Vec4 along = vel - into;
        along.w = 0.0f;
        float angle = FUN_0000c6f4(Length(into), Length(along));
        if (!DAT_003e1e14) {
            DAT_003e1e20 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
            DAT_003e1e14 = 1;
        }
        float speed = Length(into);
        if (along != DAT_003e1e20) {
            Vec4 rub = along;
            Normalize(rub);
            rub *= friction * speed;
            if (Length(along) > Length(rub))
                along -= rub;
            else
                along = DAT_003e1e20;
        }
        Mat4 ground;            /* the body's own frame laid on the surface */
        ground.r2 = normal;
        ground.r0 = self->unkd0.r0;
        FUN_00022520(&ground.r1, &ground.r2, &ground.r0);
        Normalize(ground.r1);
        float part = 1.0f;
        float spin = self->top_spin;
        if (spin < 0.0f)
            part = Clamp((angle - DAT_0037c424) / (DAT_0037c428 - DAT_0037c424), DAT_0037c42c, DAT_0037c430);
        along += (spin * (friction * DAT_003ea640 * (part * (speed * bounce)))) * ground.r1;
        float left = Clamp(1.0f - friction * DAT_003ea63c, DAT_0037c434, DAT_0037c438);
        self->top_spin *= left;
        self->side_spin *= left;
        if (speed > DAT_0037c43c || self->hits < 2) {
            self->state = BODY_BOUNCED;
            ++self->hits;
            into *= -bounce;
        } else {
            into = DAT_003e1e20;
            Vec4 zero = DAT_003e1e20;
            if (along != DAT_003e1e20) {
                self->state = BODY_SLIDING;
            } else {
                self->state = BODY_RESTING;
                self->vel = zero;
            }
            self->top_spin = 0.0f;
            self->side_spin = 0.0f;
        }
        vel = along + into;
        if (self->hits == 1 && back != 1.0f) {
            self->turned_back = true;
            if (back >= 0.0f) {
                Turn(vel, self->random.Between(-PI / 12.0f, PI / 12.0f));
                vel *= back;
            } else {
                vel *= -back;
            }
        }
        self->start = self->pos;
        FUN_00022570(&self->start_vel, &self->to_throw, &vel);
        self->time = 0.0f;
        if (self->state == BODY_SLIDING)
            self->vel = (self->pos - last) * TICKS_PER_SECOND;
    } else {
        self->state = BODY_FLYING;
    }
    if (self->state == BODY_SLIDING)
        FUN_000c6da0(self, &self->vel);
}
