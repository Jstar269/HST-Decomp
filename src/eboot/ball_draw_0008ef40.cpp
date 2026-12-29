/* HSTMATCH module=EBOOT.BIN start=0x0008ef40 end=0x0008f948 symbol=FUN_0008ef40 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Draws the ball: keeps it at least a few pixels wide on the screen, lays its shadow on the ground below it (or on what a ray down from it hits) and adds the glow that says whether the ball is in or out. */
#include "hst/blob_shadow.h"

#pragma inline_depth(8)

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define SCREEN_CENTER 2048.0f
#define PLAYER_MAX 12
#define GLOW_COUNT 2

/* Ball::state */
#define BALL_HELD 1
#define BALL_SERVE 3
#define BALL_HIDDEN 5

/* Ball::shadow_kind */
#define SHADOW_FIXED 0
#define SHADOW_BELOW 1
#define SHADOW_LIGHT 2

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct View {
    char pad000[0xd0];
    Mat4 to_clip;               /* 0x0d0 */
    char pad110[0xc0];
    Vec4 eye;                   /* 0x1d0 */
};

struct Model {
    char pad00[0x60];
    Vec4 pos;                   /* 0x60 */
    char pad70[0x140];
};


struct Material {
    char pad00[0x21];
    unsigned char lit;          /* 0x21 */
    char pad22[0x2e];
};

struct Glow {
    char pad00[0x10];
    Mat4 mat;                   /* 0x10 */
    char pad50[0x20];
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;                   /* 0x010 */
    Vec4 vel;                   /* 0x020 */
    char pad030[0xe0];
    float radius;               /* 0x110 */
    char pad114[0xc0];
    int bounces;                /* 0x1d4 */
    char pad1d8[0x44];
    float shadow_size[2];       /* 0x21c near the ground, high up */
    float shadow_alpha[2];      /* 0x224 near the ground, high up */
    int state;                  /* 0x22c */
    char pad230[0x60];
    Model model;                /* 0x290 */
    float model_size;           /* 0x440 width of the model at 100 per cent */
    int shadow_kind;            /* 0x444 */
    BlobShadow shadow;              /* 0x448 */
    Material material;          /* 0x450 */
    Glow glow[GLOW_COUNT];      /* 0x4a0 */

    float Radius() const { return radius; }
};

struct Player {
    char pad000[0x5a8];
    float side;                 /* 0x5a8 sign of the half of the court */
};

struct Game {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
    char pad40[0x30];
    Player *player[PLAYER_MAX]; /* 0x70 */
};

struct Rally {
    char pad00[0x50];
    int server;                 /* 0x50 */
};

struct Court {
    char pad0000[0x4c];
    void *world;                /* 0x004c */
    char pad0050[0x12f0];
    float min_x, max_x;         /* 0x1340 flat part of the ground */
    float min_z, max_z;         /* 0x1348 */
};

struct Marker {
    char pad00[0xc];
    float time;                 /* 0x0c */
};

struct Hit {
    Vec4 pos;                   /* 0x00 */
    Vec4 unk10;
    Vec4 normal;                /* 0x20 */
    float dist;                 /* 0x30 */
    float unk34;
    int unk38;
    int unk3c;
    int unk40;
    char pad44[0x4c];
    Hit() : dist(3.4028235e38f), unk34(0.0f), unk3c(0), unk40(0) {}
};

struct Ray {
    Vec4 start;
    Vec4 dir;
};

extern Game *DAT_003386b0;
extern View *DAT_003386cc;
extern Rally *DAT_00338b44;
extern Court *DAT_003402a0;
extern View *DAT_003313c4;
extern int DAT_002d5ab0;                /* what is drawn, one bit for each kind */
extern char DAT_00311170;
extern Mat4 DAT_0032b190;
extern Marker DAT_00338760;
extern signed char DAT_003386d1;
extern Vec4 DAT_003386e0;
extern const Mat4 DAT_002bc410;
extern float DAT_002d279c;              /* size of the ball against its radius */
extern float DAT_002d27a0;        /* smallest width on the screen */
extern const float DAT_002d2810;        /* extra width of the glow */
extern const float DAT_002d2814;
extern float DAT_002d2818, DAT_002d281c, DAT_002d2820;

extern "C" {
void FUN_00050824(void *, View *);
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_000550ec(float, Model *);
void FUN_000550c8(Model *, const Vec4 *);
unsigned char FUN_000558e4(void *, Hit *, Ray *, int, int, int, int);
float FUN_000224d8(const Vec4 *, const Vec4 *);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
Vec4 *FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0006e110(BlobShadow *, float, float);
void FUN_0006e28c(BlobShadow *, float);
void FUN_0005cc18(View *, int, Vec4 *, Vec4 *);
void FUN_0006e7dc(BlobShadow *, const Mat4 *);
void FUN_0006e870(BlobShadow *, View *);
void FUN_00051490(Material *, int, int, int, int, int, int);
float FUN_000ad6a0(Player *, float *, float *, float *, float *, int, int, const Vec4 *);
Player *FUN_000904dc(Ball *);
int FUN_000a9d20(Player *, const Vec4 *, int);
void FUN_0005a770(Glow *, Material *, View *, int);
void FUN_0005185c(Material *);
void FUN_0005f1e8(Model *, View *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022418(&a, &a, &b); return a; }
inline Vec4 &operator*=(Vec4 &a, float s) { FUN_00022498(&a, &a, s); return a; }
inline Vec4 operator-(const Vec4 &a) { return Vec4(-a.x, -a.y, -a.z, -a.w); }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_000224d8(&a, &b); }
inline void Normalize(Vec4 &v) { FUN_00022518(&v, &v); v.w = 0.0f; }

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline const float &Max(const float &a, const float &b)
{
    return a < b ? b : a;
}

static inline float Lerp(const float *range, float t)
{
    return range[0] + t * (range[1] - range[0]);
}

static inline const Vec4 &Down()
{
    if (!DAT_003386d1) {
        DAT_003386e0 = Vec4(0.0f, 20.0f, 0.0f, 0.0f);
        DAT_003386d1 = 1;
    }
    return DAT_003386e0;
}

static inline Marker *ActiveMarker()
{
    return DAT_00338760.time > 0.0f ? &DAT_00338760 : 0;
}

static inline float OutBand(Player *player, float *a, float *b, float *lo, float *hi, int kind, int mode, const Vec4 &pos)
{
    Vec4 p = pos;
    return FUN_000ad6a0(player, a, b, lo, hi, kind, mode, &p);
}

static inline int IsDeep(Player *player, const Vec4 &pos, int flag)
{
    Vec4 p = pos;
    return FUN_000a9d20(player, &p, flag);
}

static inline Ray DownRay(const Vec4 &start)
{
    Ray ray;
    ray.dir = Down();
    ray.start = start;
    return ray;
}

static inline Vec4 Scaled(const Vec4 &v, float s)
{
    return v * s;
}

/* Keeps the y axis and makes the other two fit to it. */
static inline void KeepY(Mat4 &m)
{
    if (Dot(m.r1, m.r0) < 0.98f) {
        Normalize(m.r1);
        FUN_000224f8(&m.r2, &m.r0, &m.r1);
        Normalize(m.r2);
        FUN_000224f8(&m.r0, &m.r1, &m.r2);
        m.r3 = m.r3;
    } else {
        Normalize(m.r1);
        FUN_000224f8(&m.r0, &m.r1, &m.r2);
        Normalize(m.r0);
        FUN_000224f8(&m.r2, &m.r0, &m.r1);
        m.r3 = m.r3;
    }
}

extern "C" void FUN_0008ef40(Ball *self)
{
    int mode = DAT_003386b0->mode;
    if (mode == 1 || mode == 2 || mode == 3 || self->state == BALL_HIDDEN)
        return;
    if (!(DAT_002d5ab0 & 0x400))
        return;

    View *view = DAT_003386cc;
    FUN_00050824(&DAT_00311170, view);

    float size = DAT_002d279c * self->Radius();
    Vec4 screen = self->pos;
    FUN_00022548(&screen, &view->to_clip, &screen);
    screen.x = size;
    FUN_00022548(&screen, &DAT_0032b190, &screen);
    if (screen.w <= 0.0f)
        return;
    screen.x /= screen.w;
    screen.x -= SCREEN_CENTER;
    screen.x += 1.0f;
    if (screen.x <= 0.0f)
        return;
    if (screen.x <= DAT_002d27a0) {
        float grow = DAT_002d27a0 / screen.x;
        screen.x *= grow;
        size *= grow;
    }
    float glow_size = size * (screen.x + DAT_002d2810) / screen.x;
    FUN_000550ec(size / self->model_size, &self->model);

    Vec4 pos = self->pos;
    if (self->state != BALL_HELD)
        pos.y -= size - self->radius;
    FUN_000550c8(&self->model, &pos);

    Mat4 m = DAT_002bc410;
    m.r3 = self->model.pos;
    m.r3.y = 0.0f;
    bool flag = true;
    Court *court = DAT_003402a0;
    float x = m.r3.x, z = m.r3.z;
    Vec4 areaMin(court->min_x, 0.0f, court->min_z, 0.0f);
    Vec4 areaMax(court->max_x, 0.0f, court->max_z, 0.0f);
    if (x < areaMin.x || x > areaMax.x || z < areaMin.z || z > areaMax.z) {
        Hit hit;
        Ray ray = DownRay(Vec4(m.r3.x, self->model.pos.y, m.r3.z, 0.0f));
        if (FUN_000558e4(court->world, &hit, &ray, 0, 0, 0, 1)) {
            m.r3 = hit.pos;
            m.r1 = -hit.normal;
            KeepY(m);
        } else {
            flag = false;
        }
    }
    if (flag) {
        switch (self->shadow_kind) {
        case SHADOW_FIXED:
            break;
        case SHADOW_BELOW: {
            float t = Clamp((-self->pos.y - size) / DAT_002d2814, DAT_002d2818, DAT_002d281c);
            float width = size * Lerp(self->shadow_size, t);
            float alpha = Max(DAT_002d2820, Lerp(self->shadow_alpha, t));
            FUN_0006e110(&self->shadow, width, width);
            FUN_0006e28c(&self->shadow, alpha);
            break;
        }
        case SHADOW_LIGHT: {
            Vec4 dir;
            FUN_0005cc18(DAT_003313c4, 0, &dir, 0);
            Normalize(dir);
            if (dir.y != 0.0f) {
                float k = -self->pos.y / dir.y;
                dir.y = 0.0f;
                Vec4 offset = Scaled(dir, k);
                m.r3 += offset;
            }
            break;
        }
        }
        m.r3.y -= 0.02f;
        FUN_0006e7dc(&self->shadow, &m);
        FUN_0006e870(&self->shadow, view);
    }

    self->material.lit = 0;
    FUN_00051490(&self->material, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    flag = false;
    if (self->state == BALL_SERVE) {
        float a, b, c, d;
        if (0.0f == OutBand(DAT_003386b0->player[DAT_00338b44->server], &a, &b, &c, &d, 0, 1, self->pos))
            flag = true;
    } else if (ActiveMarker() && (self->vel.y >= 0.0f || self->bounces > 0)) {
        Player *player = FUN_000904dc(self);
        if (IsDeep(player, self->pos, 1) && self->pos.z * player->side < 0.0f)
            flag = true;
    }

    Glow *glow = &self->glow[flag];
    glow->mat.r3 = self->model.pos;
    glow->mat.r2 = glow->mat.r3 - view->eye;
    glow->mat.r1 = DAT_002bc410.r1;
    Normalize(glow->mat.r2);
    FUN_000224f8(&glow->mat.r0, &glow->mat.r1, &glow->mat.r2);
    Normalize(glow->mat.r0);
    FUN_000224f8(&glow->mat.r1, &glow->mat.r2, &glow->mat.r0);
    glow->mat.r3 = glow->mat.r3;
    glow->mat.r0 *= glow_size;
    glow->mat.r1 *= glow_size;
    glow->mat.r2 *= glow_size;
    FUN_0005a770(glow, &self->material, view, 0);
    FUN_0005185c(&self->material);

    self->material.lit = 1;
    FUN_00051490(&self->material, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    FUN_0005185c(&self->material);
    FUN_0005f1e8(&self->model, view);
}
