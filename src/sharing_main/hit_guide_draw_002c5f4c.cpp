/* HSTMATCH module=hstp_trans_main.prx start=0x002c5f4c end=0x002c64b0 symbol=FUN_002c5f4c lang=c++ */
/* Reconstruction by an AI agent: port of hit_guide_draw_002b6274.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Settings {
    char pad000[0x140];
    int guide;   /* 0x140 */
};

struct Chara {
    char pad00[0x2c];
    float reach; /* 0x2c */
};

struct Shape {
    char pad00[10];
    short id;    /* 0x0a */
};

struct Model;

struct Player {
    char pad000[0x148];
    int slot;     /* 0x148 */
    char pad14c[4];
    int hand;     /* 0x150 */
    Shape *shape; /* 0x154 */
    char pad158[0x580 - 0x158];
    Vec4 pos;     /* 0x580 */
    char pad590[0x10];
    Vec4 scale;   /* 0x5a0 */
    char pad5b0[0xc];
    Model *model; /* 0x5bc */
};

struct Ball {
    char pad000[0x234];
    int player; /* 0x234 */
};

struct Game {
    char pad00[0x88];
    Ball *ball; /* 0x88 */
};

struct Canvas {
    char pad000[0x910];
};

struct HitGuide {
    char pad000[0x3c];
    u8 on;            /* 0x3c */
    char pad03d[3];
    Canvas canvas;    /* 0x40 */
    Vec4 hit;         /* 0x950 */
    char pad960[0x10];
    Vec4 target;      /* 0x970 */
    float shiftX;     /* 0x980 */
    float shiftZ;     /* 0x984 */
    float width;      /* 0x988 */
    float left;       /* 0x98c */
    float right;      /* 0x990 */
    float alpha;      /* 0x994 */
    short spin;       /* 0x998 */
    u8 showReach : 1; /* 0x99a */
    u8 showArrow : 1;
    u8 back : 1;
};

enum {
    MARK_TARGET = 0,
    MARK_HIT = 1,
    MARK_HIT_RIGHT = 2,
    MARK_HIT_LEFT = 3,
    MARK_REACH = 4,
    MARK_ARROW = 5,
    MARK_ARROW_LEFT = 6,
    MARK_ARROW_RIGHT = 7
};

#define SHAPE_TEST 50 /* id / 10 of the shapes that show everything */
#define GROUND_Y (-0.04f)
#define CM 0.01f

extern "C" {
extern Game *DAT_003e19f0;
extern char DAT_003ba4b0[];
extern void *DAT_003da704;
extern int DAT_003ea5c4, DAT_003ea5c8;
extern float DAT_003ea5dc;
extern float DAT_003ac34c, DAT_003ac358;
extern float DAT_003ac350, DAT_003ac354;
extern float DAT_003ac3c8, DAT_003ac3cc, DAT_003ac3d0, DAT_003ac3d4;
Player *FUN_00089f84(Game *);
Settings *FUN_0023ce60(void);
void FUN_00051138(void *, void *);
void FUN_00051e30(Canvas *, int, int, int, int, int, int);
void FUN_0005360c(Canvas *);
void FUN_000522c0(Canvas *);
Chara *FUN_000b6e80(Player *);
float FUN_00170860(Chara *, Shape *, int);
float FUN_00170910(Chara *, Shape *);
const Vec4 *FUN_0009575c(Model *);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_002c64b0(HitGuide *, int, float, float, float, const Vec4 *, const Vec4 *);
}

inline Vec4 &operator+=(Vec4 &a, const Vec4 &b)
{
    FUN_00022440(&a, &a, &b);
    return a;
}

inline Vec4 &operator*=(Vec4 &a, const Vec4 &b)
{
    FUN_00022478(&a, &a, &b);
    return a;
}

inline const float &Max(const float &a, const float &b)
{
    return a < b ? b : a;
}

inline float Floor(const float &v, const float &lo)
{
    return v < lo ? lo : v;
}

inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

inline float Mix(float a, float b, float rate)
{
    return a + rate * (b - a);
}

/* Draws the marks of the hitting guide on the ground: the player's reach, the hit point and the target of the ball. */
extern "C" void FUN_002c5f4c(HitGuide *self)
{
    Player *player = FUN_00089f84(DAT_003e19f0);
    Ball *ball = DAT_003e19f0->ball;
    if (self->on == 0)
        return;
    int guide = FUN_0023ce60()->guide;
    bool showTarget = guide == 0 || guide == 1;
    bool showHit = guide == 0;
    if (player->shape->id / 10 == SHAPE_TEST) {
        showTarget = true;
        showHit = true;
    }
    if (!showTarget && !showHit)
        return;
    Vec4 scale = player->scale;
    FUN_00051138(DAT_003ba4b0, DAT_003da704);
    FUN_00051e30(&self->canvas, 0, 0, 480, 272, 0, 0);
    FUN_0005360c(&self->canvas);
    if (showHit && self->showReach) {
        Vec4 pos = player->pos;
        pos.y = GROUND_Y;
        float start = CM * FUN_00170860(FUN_000b6e80(player), player->shape, 0);
        float step = CM * FUN_00170910(FUN_000b6e80(player), player->shape);
        float front = start + (float)DAT_003ea5c4 * step;
        float back = -start + (float)DAT_003ea5c8 * step;
        float depth = 0.5f * (front - back);
        pos.z += CM * DAT_003ea5dc;
        pos.z += front - depth;
        float width = depth / 8.0f;
        float side = CM * FUN_000b6e80(player)->reach - 0.5f * width;
        if (self->back != (player->hand == 0)) {
            side = -side;
            width = -width;
        }
        pos.x += side;
        FUN_002c64b0(self, MARK_REACH, width, depth, self->alpha, &pos, &scale);
        if (ball->player == player->slot) {
            int mark = MARK_HIT;
            if (self->spin > 0)
                mark = MARK_HIT_RIGHT;
            else if (self->spin < 0)
                mark = MARK_HIT_LEFT;
            Vec4 hit = self->hit;
            hit += *FUN_0009575c(player->model);
            hit.y = GROUND_Y;
            hit *= scale;
            FUN_002c64b0(self, mark, DAT_003ac358, DAT_003ac358, -1.0f, &hit, &scale);
        }
    }
    if (showTarget) {
        Vec4 target = self->target;
        target.y = GROUND_Y;
        if (self->showArrow) {
            int mark = MARK_ARROW;
            if (self->spin > 0)
                mark = MARK_ARROW_RIGHT;
            else if (self->spin < 0)
                mark = MARK_ARROW_LEFT;
            Vec4 arrow = target;
            arrow.x += self->shiftX;
            arrow.z += self->shiftZ;
            float width = self->width;
            float half = 0.5f * (self->right - self->left);
            width = Floor(width, DAT_003ac350);
            half = Floor(half, DAT_003ac350);
            float rate = (Max(width, half) - DAT_003ac350) / (DAT_003ac354 - DAT_003ac350);
            FUN_002c64b0(self, mark, 1.3f, 1.3f,
                         Mix(DAT_003ac3d0, DAT_003ac3d4, Clamp(rate, DAT_003ac3c8, DAT_003ac3cc)),
                         &arrow, &scale);
        }
        FUN_002c64b0(self, MARK_TARGET, DAT_003ac34c, DAT_003ac34c, -1.0f, &target, &scale);
    }
    FUN_000522c0(&self->canvas);
}
