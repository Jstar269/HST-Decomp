/* HSTMATCH module=EBOOT.BIN start=0x002b6274 end=0x002b67d8 symbol=FUN_002b6274 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Game *DAT_003386b0;
extern char DAT_00311170[];
extern void *DAT_003313c4;
extern int DAT_00341284, DAT_00341288;
extern float DAT_0034129c;
extern float DAT_00303100, DAT_0030310c;
extern float DAT_00303104, DAT_00303108;
extern float DAT_0030312c, DAT_00303130, DAT_00303134, DAT_00303138;
Player *FUN_0008882c(Game *);
Settings *FUN_0022cd60(void);
void FUN_00050824(void *, void *);
void FUN_00051490(Canvas *, int, int, int, int, int, int);
void FUN_00052b4c(Canvas *);
void FUN_0005185c(Canvas *);
Chara *FUN_000b3c68(Player *);
float FUN_001640d0(Chara *, Shape *, int);
float FUN_00164290(Chara *, Shape *);
const Vec4 *FUN_00093838(Model *);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_002b67d8(HitGuide *, int, float, float, float, const Vec4 *, const Vec4 *);
}

inline Vec4 &operator+=(Vec4 &a, const Vec4 &b)
{
    FUN_00022418(&a, &a, &b);
    return a;
}

inline Vec4 &operator*=(Vec4 &a, const Vec4 &b)
{
    FUN_00022450(&a, &a, &b);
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
extern "C" void FUN_002b6274(HitGuide *self)
{
    Player *player = FUN_0008882c(DAT_003386b0);
    Ball *ball = DAT_003386b0->ball;
    if (self->on == 0)
        return;
    int guide = FUN_0022cd60()->guide;
    bool showTarget = guide == 0 || guide == 1;
    bool showHit = guide == 0;
    if (player->shape->id / 10 == SHAPE_TEST) {
        showTarget = true;
        showHit = true;
    }
    if (!showTarget && !showHit)
        return;
    Vec4 scale = player->scale;
    FUN_00050824(DAT_00311170, DAT_003313c4);
    FUN_00051490(&self->canvas, 0, 0, 480, 272, 0, 0);
    FUN_00052b4c(&self->canvas);
    if (showHit && self->showReach) {
        Vec4 pos = player->pos;
        pos.y = GROUND_Y;
        float start = CM * FUN_001640d0(FUN_000b3c68(player), player->shape, 0);
        float step = CM * FUN_00164290(FUN_000b3c68(player), player->shape);
        float front = start + (float)DAT_00341284 * step;
        float back = -start + (float)DAT_00341288 * step;
        float depth = 0.5f * (front - back);
        pos.z += CM * DAT_0034129c;
        pos.z += front - depth;
        float width = depth / 8.0f;
        float side = CM * FUN_000b3c68(player)->reach - 0.5f * width;
        if (self->back != (player->hand == 0)) {
            side = -side;
            width = -width;
        }
        pos.x += side;
        FUN_002b67d8(self, MARK_REACH, width, depth, self->alpha, &pos, &scale);
        if (ball->player == player->slot) {
            int mark = MARK_HIT;
            if (self->spin > 0)
                mark = MARK_HIT_RIGHT;
            else if (self->spin < 0)
                mark = MARK_HIT_LEFT;
            Vec4 hit = self->hit;
            hit += *FUN_00093838(player->model);
            hit.y = GROUND_Y;
            hit *= scale;
            FUN_002b67d8(self, mark, DAT_0030310c, DAT_0030310c, -1.0f, &hit, &scale);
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
            width = Floor(width, DAT_00303104);
            half = Floor(half, DAT_00303104);
            float rate = (Max(width, half) - DAT_00303104) / (DAT_00303108 - DAT_00303104);
            FUN_002b67d8(self, mark, 1.3f, 1.3f,
                         Mix(DAT_00303134, DAT_00303138, Clamp(rate, DAT_0030312c, DAT_00303130)),
                         &arrow, &scale);
        }
        FUN_002b67d8(self, MARK_TARGET, DAT_00303100, DAT_00303100, -1.0f, &target, &scale);
    }
    FUN_0005185c(&self->canvas);
}
