/* HSTMATCH module=hstp_trans_main.prx start=0x00090ad0 end=0x00091548 symbol=FUN_00090ad0 lang=c++ data=0x003789f4 */
/* Reconstruction by an AI agent: port of ball_draw_0008ef40.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

extern Game *DAT_003e19f0;
extern View *DAT_003e1a0c;
extern Rally *DAT_003e1e84;
extern Court *DAT_003e95e0;
extern View *DAT_003da704;
extern int DAT_0037c440;                /* what is drawn, one bit for each kind */
extern char DAT_003ba4b0;
extern Mat4 DAT_003d44d0;
extern Marker DAT_003e1aa0;
extern signed char DAT_003e1a11;
extern Vec4 DAT_003e1a20;
extern const Mat4 DAT_002cc260;
extern float DAT_00378884;              /* size of the ball against its radius */
extern float DAT_00378888;        /* smallest width on the screen */
extern const float DAT_00378a24;        /* extra width of the glow */
extern const float DAT_00378a28;
extern float DAT_00378a2c, DAT_00378a30, DAT_00378a34;

extern const char DAT_00378890[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003788e0[];       /* "Ball" */

extern "C" {
void FUN_0008f568(...);
void FUN_00051138(void *, View *);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_00055c0c(float, Model *);
void FUN_00055be8(Model *, const Vec4 *);
unsigned char FUN_00056490(void *, Hit *, Ray *, int, int, int, int);
float FUN_00022500(const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0006f80c(BlobShadow *, float, float);
void FUN_0006f988(BlobShadow *, float);
void FUN_0005d9a4(View *, int, Vec4 *, Vec4 *);
void FUN_0006ff9c(BlobShadow *, const Mat4 *);
void FUN_00070030(BlobShadow *, View *);
void FUN_00051e30(Material *, int, int, int, int, int, int);
float FUN_000b01d8(Player *, float *, float *, float *, float *, int, int, const Vec4 *);
Player *FUN_00092148(Ball *);
int FUN_000ac714(Player *, const Vec4 *, int);
void FUN_0005b540(Glow *, Material *, View *, int);
void FUN_000522c0(Material *);
void FUN_0005ffd8(Model *, View *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }
inline Vec4 &operator*=(Vec4 &a, float s) { FUN_000224c0(&a, &a, s); return a; }
inline Vec4 operator-(const Vec4 &a) { return Vec4(-a.x, -a.y, -a.z, -a.w); }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_00022500(&a, &b); }
inline void Normalize(Vec4 &v) { FUN_00022540(&v, &v); v.w = 0.0f; }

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
    if (!DAT_003e1a11) {
        DAT_003e1a20 = Vec4(0.0f, 20.0f, 0.0f, 0.0f);
        DAT_003e1a11 = 1;
    }
    return DAT_003e1a20;
}

static inline Marker *ActiveMarker()
{
    return DAT_003e1aa0.time > 0.0f ? &DAT_003e1aa0 : 0;
}

static inline float OutBand(Player *player, float *a, float *b, float *lo, float *hi, int kind, int mode, const Vec4 &pos)
{
    Vec4 p = pos;
    return FUN_000b01d8(player, a, b, lo, hi, kind, mode, &p);
}

static inline int IsDeep(Player *player, const Vec4 &pos, int flag)
{
    Vec4 p = pos;
    return FUN_000ac714(player, &p, flag);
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
        FUN_00022520(&m.r2, &m.r0, &m.r1);
        Normalize(m.r2);
        FUN_00022520(&m.r0, &m.r1, &m.r2);
        m.r3 = m.r3;
    } else {
        Normalize(m.r1);
        FUN_00022520(&m.r0, &m.r1, &m.r2);
        Normalize(m.r0);
        FUN_00022520(&m.r2, &m.r0, &m.r1);
        m.r3 = m.r3;
    }
}

extern "C" void FUN_00090ad0(Ball *self)
{
    int mode = DAT_003e19f0->mode;
    if (mode == 1 || mode == 2 || mode == 3 || self->state == BALL_HIDDEN)
        return;
    if (!(DAT_0037c440 & 0x400))
        return;

    View *view = DAT_003e1a0c;
    FUN_00051138(&DAT_003ba4b0, view);

    float size = DAT_00378884 * self->Radius();
    Vec4 screen = self->pos;
    FUN_00022570(&screen, &view->to_clip, &screen);
    screen.x = size;
    FUN_00022570(&screen, &DAT_003d44d0, &screen);
    if (screen.w <= 0.0f)
        return;
    screen.x /= screen.w;
    screen.x -= SCREEN_CENTER;
    screen.x += 1.0f;
    if (screen.x <= 0.0f)
        return;
    if (screen.x <= DAT_00378888) {
        float grow = DAT_00378888 / screen.x;
        screen.x *= grow;
        size *= grow;
    }
    float glow_size = size * (screen.x + DAT_00378a24) / screen.x;
    FUN_00055c0c(size / self->model_size, &self->model);

    Vec4 pos = self->pos;
    if (self->state != BALL_HELD)
        pos.y -= size - self->radius;
    FUN_00055be8(&self->model, &pos);

    Mat4 m = DAT_002cc260;
    m.r3 = self->model.pos;
    m.r3.y = 0.0f;
    bool flag = true;
    Court *court = DAT_003e95e0;
    float x = m.r3.x, z = m.r3.z;
    Vec4 areaMin(court->min_x, 0.0f, court->min_z, 0.0f);
    Vec4 areaMax(court->max_x, 0.0f, court->max_z, 0.0f);
    if (!(areaMin.x <= areaMax.x)) {
        FUN_0008f568(DAT_00378890, "areaMin.x <= areaMax.x", DAT_003788e0, 543);
        for (;;) {
        }
    }
    if (!(areaMin.z <= areaMax.z)) {
        FUN_0008f568(DAT_00378890, "areaMin.z <= areaMax.z", DAT_003788e0, 544);
        for (;;) {
        }
    }
    if (x < areaMin.x || x > areaMax.x || z < areaMin.z || z > areaMax.z) {
        Hit hit;
        Ray ray = DownRay(Vec4(m.r3.x, self->model.pos.y, m.r3.z, 0.0f));
        if (FUN_00056490(court->world, &hit, &ray, 0, 0, 0, 1)) {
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
            float t = Clamp((-self->pos.y - size) / DAT_00378a28, DAT_00378a2c, DAT_00378a30);
            float width = size * Lerp(self->shadow_size, t);
            float alpha = Max(DAT_00378a34, Lerp(self->shadow_alpha, t));
            FUN_0006f80c(&self->shadow, width, width);
            FUN_0006f988(&self->shadow, alpha);
            break;
        }
        case SHADOW_LIGHT: {
            Vec4 dir;
            FUN_0005d9a4(DAT_003da704, 0, &dir, 0);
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
        FUN_0006ff9c(&self->shadow, &m);
        FUN_00070030(&self->shadow, view);
    }

    self->material.lit = 0;
    FUN_00051e30(&self->material, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    flag = false;
    if (self->state == BALL_SERVE) {
        float a, b, c, d;
        if (0.0f == OutBand(DAT_003e19f0->player[DAT_003e1e84->server], &a, &b, &c, &d, 0, 1, self->pos))
            flag = true;
    } else if (ActiveMarker() && (self->vel.y >= 0.0f || self->bounces > 0)) {
        Player *player = FUN_00092148(self);
        if (IsDeep(player, self->pos, 1) && self->pos.z * player->side < 0.0f)
            flag = true;
    }

    Glow *glow = &self->glow[flag];
    glow->mat.r3 = self->model.pos;
    glow->mat.r2 = glow->mat.r3 - view->eye;
    glow->mat.r1 = DAT_002cc260.r1;
    Normalize(glow->mat.r2);
    FUN_00022520(&glow->mat.r0, &glow->mat.r1, &glow->mat.r2);
    Normalize(glow->mat.r0);
    FUN_00022520(&glow->mat.r1, &glow->mat.r2, &glow->mat.r0);
    glow->mat.r3 = glow->mat.r3;
    glow->mat.r0 *= glow_size;
    glow->mat.r1 *= glow_size;
    glow->mat.r2 *= glow_size;
    FUN_0005b540(glow, &self->material, view, 0);
    FUN_000522c0(&self->material);

    self->material.lit = 1;
    FUN_00051e30(&self->material, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    FUN_000522c0(&self->material);
    FUN_0005ffd8(&self->model, view);
}
