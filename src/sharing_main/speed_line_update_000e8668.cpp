/* HSTMATCH module=hstp_trans_main.prx start=0x000e8668 end=0x000e8c68 symbol=FUN_000e8668 lang=c++ */
/* Reconstruction by an AI agent: port of speed_line_update_000e3cd8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Particle emitter: moves the emission point in front of the camera, starts new particles at the configured interval and advances the three two-step timers and the approach of every live one. */

#pragma inline_depth(8)

#define PI 3.14159274f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Phase {
    int step;                           /* 0x00 */
    int time;                           /* 0x04 */
};

struct Particle {
    bool alive;                         /* 0x00 */
    int life_step, life_time;           /* 0x04 */
    int approach;                       /* 0x0c */
    int life[2];                        /* 0x10 */
    float size[3];                      /* 0x18 */
    char pad24[0x30 - 0x24];
    Vec4 pos;                           /* 0x30 */
    float pitch, yaw, roll;             /* 0x40 */
    char pad4c[4];
    int fade[2];                        /* 0x50 */
    int fade_step, fade_time;           /* 0x58 */
    int grow[2];                        /* 0x60 */
    int grow_step, grow_time;           /* 0x68 */
};

struct Config {
    short unk00;
    short capacity;                     /* 0x02 */
    char pad04[4];
    float interval;                     /* 0x08 */
    float distance;                     /* 0x0c */
    int life;                           /* 0x10 */
    float life_ratio, fade_ratio, grow_ratio;   /* 0x14 */
    short approach;                     /* 0x20 */
    float size[3];                      /* 0x24 */
    float size_random;                  /* 0x30 */
    signed char oriented;               /* 0x34 */
};

struct Emitter {
    char pad00[0x3c];
    Config *config;                     /* 0x3c */
    char pad40[0x10];
    Particle *particle;                 /* 0x50 */
    char pad54[4];
    bool enabled, emitting, started;    /* 0x58 */
    int next;                           /* 0x5c */
    float timer;                        /* 0x60 */
    char pad64[0xc];
    Vec4 pos;                           /* 0x70 */
    char pad80[0x10];
    Vec4 dir;                           /* 0x90 */
    int live;                           /* 0xa0 */
    float alpha;                        /* 0xa4 */
    float unka8;                        /* 0xa8 */
    int unkac;                          /* 0xac */
};

struct Camera {
    char pad000[0x1e0];
    Vec4 dir;                           /* 0x1e0 */
};

extern Camera *DAT_003da704;

extern "C" {
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0001d5e4(Mat4 *, const Vec4 *);
float FUN_0001d4f4(const Vec4 *);
float FUN_0001d54c(const Vec4 *);
unsigned FUN_0001342c();
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }

inline Vec4 Lerp(const Vec4 &a, const Vec4 &b, float t) { return a + (b - a) * t; }

static inline float RandomBetween(float lo, float hi) { return lo + (hi - lo) * 4.656613e-10f * (float)(int)(FUN_0001342c() & ~0x7ff); }

extern "C" void FUN_000e8668(Emitter *self)
{
    if (!self->enabled)
        return;
    if (!self->emitting) {
        if (self->alpha > 0.0f)
            self->alpha -= 0.1f;
        else
            self->alpha = 0.0f;
        return;
    }
    self->unka8 -= 4.0f;
    self->unkac += 30;
    if (self->unka8 < 0.0f)
        self->unka8 = 0.0f;
    Vec4 pos;
    pos = self->pos;
    pos += DAT_003da704->dir * self->config->distance;
    self->started = true;
    if (self->started) {
        self->timer -= 1.0f;
        while (self->timer <= 0.0f && self->live < self->config->capacity) {
            Particle *p = &self->particle[self->next];
            p->alive = true;
            p->life_step = 0;
            p->life_time = 0;
            p->fade_step = 0;
            p->fade_time = 0;
            p->grow_step = 0;
            p->grow_time = 0;
            p->pos = pos;
            if (self->config->oriented) {
                Mat4 m;
                FUN_0001d5e4(&m, &self->dir);
                p->pitch = FUN_0001d4f4(&m.r2);
                p->yaw = FUN_0001d54c(&m.r2);
            } else {
                p->pitch = 0.0f;
                p->yaw = 0.0f;
            }
            p->roll = RandomBetween(-PI, PI);
            p->approach = 0;
            for (int i = 0; i < 2; i++) {
                if (i == 0) {
                    p->life[i] = (int)((float)self->config->life * self->config->life_ratio);
                    p->fade[i] = (int)((float)self->config->life * self->config->fade_ratio);
                    p->grow[i] = (int)((float)self->config->life * self->config->grow_ratio);
                } else {
                    p->life[i] = (int)((float)self->config->life * (1.0f - self->config->life_ratio));
                    p->fade[i] = (int)((float)self->config->life * (1.0f - self->config->fade_ratio));
                    p->grow[i] = (int)((float)self->config->life * (1.0f - self->config->grow_ratio));
                }
            }
            float scale = 1.0f - self->config->size_random * RandomBetween(0.0f, 1.0f);
            p->size[0] = self->config->size[0] * scale;
            p->size[1] = self->config->size[1] * scale;
            p->size[2] = self->config->size[2] * scale;
            self->timer += self->config->interval;
            self->next++;
            self->next %= self->config->capacity;
            self->live++;
        }
    }
    for (int i = 0; i < self->config->capacity; i++) {
        Particle *p = &self->particle[i];
        if (!p->alive)
            continue;
        if (++p->life_time >= p->life[p->life_step]) {
            if (++p->life_step == 2) {
                p->alive = false;
                self->live--;
                continue;
            }
            p->life_time = 0;
        }
        if (p->fade_step < 3) {
            p->fade_time++;
            if (p->fade_time >= p->fade[p->fade_step]) {
                p->fade_step++;
                p->fade_time = 0;
            }
        }
        if (p->grow_step < 3) {
            p->grow_time++;
            if (p->grow_time >= p->grow[p->grow_step]) {
                p->grow_step++;
                p->grow_time = 0;
            }
        }
        if (p->approach < self->config->approach) {
            p->approach++;
            float t = (float)p->approach / (float)self->config->approach;
            p->pos = Lerp(pos, p->pos, t);
            p->pos.w = 1.0f;
        }
    }
    self->alpha = 1.0f;
}
