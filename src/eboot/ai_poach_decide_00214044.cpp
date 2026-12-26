/* HSTMATCH module=EBOOT.BIN start=0x00214044 end=0x0021465c symbol=FUN_00214044 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" float sqrtf(float);

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Hit { Vec4 pos; int unk10[4]; };

struct Ball {
    char pad000[0x10];
    Vec4 pos;                           /* 0x010 */
    Vec4 speed;                         /* 0x020 */
    char pad030[0x230 - 0x30];
    int side;                           /* 0x230 */
    int player;                         /* 0x234 */
};
struct Model;
struct Player {
    char pad000[0x144];
    int side;                           /* 0x144 */
    char pad148[0x4e4 - 0x148];
    int shot;                           /* 0x4e4 */
    int unk4e8;                         /* 0x4e8 */
    char pad4ec[0x5bc - 0x4ec];
    Model *model;                       /* 0x5bc */
};
struct Game {
    char pad00[0x70];
    Player *player[4];                  /* 0x70 */
    char pad80[8];
    Ball *ball;                         /* 0x88 */
};
struct Rules {
    char pad00[0x45];
    unsigned char singles;              /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;                         /* 0x50 */
    char pad54[0x90 - 0x54];
    int rally;                          /* 0x90 */
};
/* Percentages of the computer player; the base row and the player's own row are added. */
struct AIParam {
    char pad000[0x140];
    float always;                       /* 0x140 */
    float afterShot;                    /* 0x144 */
    float outOfReach;                   /* 0x148 */
    float slowBall;                     /* 0x14c */
    float firstRally;                   /* 0x150 */
    float secondRally;                  /* 0x154 */
};

extern "C" {
extern Rules *DAT_00338b44;
extern Game *DAT_003386b0;
extern float DAT_002efad4, DAT_002efad8, DAT_002efadc, DAT_002efae0, DAT_002efae4, DAT_002efae8, DAT_002efaec;
unsigned FUN_0001342c();
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
const Vec4 *FUN_00093838(Model *);
int FUN_000a7874(Player *, Hit *, Ball *, const Vec4 *, int, int);
AIParam *FUN_00215a20(Player *);
AIParam *FUN_00215a58(Player *);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022434(&r, &a, &b);
    return r;
}
static inline float Rand01() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float MaxV(const float &a, float b) { return a > b ? a : b; }
static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
static inline bool Chance(float rate) { return Rand01() < 0.01f * rate; }

/* Decides by chance whether the computer player goes for the ball: each situation has its own percentage. */
extern "C" int FUN_00214044(Player *self)
{
    Ball *ball = DAT_003386b0->ball;
    if (Chance(MaxV(DAT_002efad4, FUN_00215a58(self)->always + FUN_00215a20(self)->always)))
        return 1;
    Player *hitter = DAT_003386b0->player[ball->player];
    if (hitter->unk4e8 == 0 && hitter->shot == 1) {
        if (Chance(MaxV(DAT_002efad8, FUN_00215a58(self)->afterShot + FUN_00215a20(self)->afterShot)))
            return 1;
    }
    int nearest = 0x7fffffff;
    bool unreachable = true;
    bool slow = true;
    float vx = ball->speed.x, vz = ball->speed.z;
    float speed = Max(DAT_002efadc, sqrtf(vx * vx + vz * vz) / 30.0f);

    int n = DAT_00338b44->singles ? 1 : 2;
    for (int i = 0; n > 0; i++) {
        Player *p = DAT_003386b0->player[i];
        if (self->side != p->side) {
            Hit hit;
            if (FUN_000a7874(p, &hit, ball, FUN_00093838(p->model), 1, 3))
                unreachable = false;
            Vec4 pos;
            pos.x = ball->pos.x;
            pos.y = ball->pos.y;
            pos.z = ball->pos.z;
            pos.w = ball->pos.w;
            Vec4 d = *FUN_00093838(p->model) - pos;
            int frames = (int)(sqrtf(d.x * d.x + d.z * d.z) / speed);
            if (frames < 30)
                slow = false;
            else
                nearest = Min(frames, nearest);
            n--;
        }
    }
    if (unreachable) {
        if (Chance(MaxV(DAT_002efae0, FUN_00215a58(self)->outOfReach + FUN_00215a20(self)->outOfReach)))
            return 1;
    }
    if (slow) {
        float rate = MaxV(DAT_002efae4, FUN_00215a58(self)->slowBall + FUN_00215a20(self)->slowBall);
        float factor = nearest >= 60 ? 2.0f : 1.0f;
        if (Rand01() < factor * (0.01f * rate))
            return 1;
    }
    if (DAT_00338b44->rally == 1 && self->side == ball->side) {
        float rate = 0.01f * MaxV(DAT_002efae8, FUN_00215a58(self)->firstRally + FUN_00215a20(self)->firstRally);
        switch (DAT_003386b0->player[DAT_00338b44->server]->shot) {
        case 2:
            rate *= 1.0f / 3.0f;
            break;
        case 0:
            break;
        case 1:
            rate *= 3.0f;
            break;
        }
        if (Rand01() < rate)
            return 1;
    }
    if (DAT_00338b44->rally == 2) {
        if (Chance(MaxV(DAT_002efaec, FUN_00215a58(self)->secondRally + FUN_00215a20(self)->secondRally)))
            return 1;
    }
    return 0;
}
