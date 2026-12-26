/* HSTMATCH module=hstp_trans_main.prx start=0x00222e98 end=0x002234e8 symbol=FUN_00222e98 lang=c++ */
/* Reconstruction by an AI agent: port of ai_poach_decide_00214044.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern char DAT_003978bc[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern char DAT_003978fc[]; /* "PlayerAI.cpp" */
extern char DAT_00397d74[]; /* "pBall->GetShotTeamNo() == m_TeamNo" */
extern Rules *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern float DAT_00397d58, DAT_00397d5c, DAT_00397d60, DAT_00397d64, DAT_00397d68, DAT_00397d6c, DAT_00397d70;
void FUN_002164c4(const char *, const char *, const char *, int);
unsigned FUN_0001342c();
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
const Vec4 *FUN_0009575c(Model *);
int FUN_000aa268(Player *, Hit *, Ball *, const Vec4 *, int, int);
AIParam *FUN_002248ac(Player *);
AIParam *FUN_0022492c(Player *);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}
static inline float Rand01() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float MaxV(const float &a, float b) { return a > b ? a : b; }
static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
static inline bool Chance(float rate) { return Rand01() < 0.01f * rate; }

#define AI_ASSERT(c, text, line) \
    if (!(c)) { \
        FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line); \
        for (;;) {} \
    }

/* Decides by chance whether the computer player goes for the ball: each situation has its own percentage. */
extern "C" int FUN_00222e98(Player *self)
{
    Ball *ball = DAT_003e19f0->ball;
    AI_ASSERT(self->side == ball->side, DAT_00397d74, 5240);
    if (Chance(MaxV(DAT_00397d58, FUN_0022492c(self)->always + FUN_002248ac(self)->always)))
        return 1;
    Player *hitter = DAT_003e19f0->player[ball->player];
    if (hitter->unk4e8 == 0 && hitter->shot == 1) {
        if (Chance(MaxV(DAT_00397d5c, FUN_0022492c(self)->afterShot + FUN_002248ac(self)->afterShot)))
            return 1;
    }
    int nearest = 0x7fffffff;
    bool unreachable = true;
    bool slow = true;
    float vx = ball->speed.x, vz = ball->speed.z;
    float speed = Max(DAT_00397d60, sqrtf(vx * vx + vz * vz) / 30.0f);

    int n = DAT_003e1e84->singles ? 1 : 2;
    for (int i = 0; n > 0; i++) {
        Player *p = DAT_003e19f0->player[i];
        if (self->side != p->side) {
            Hit hit;
            if (FUN_000aa268(p, &hit, ball, FUN_0009575c(p->model), 1, 3))
                unreachable = false;
            Vec4 pos;
            pos.x = ball->pos.x;
            pos.y = ball->pos.y;
            pos.z = ball->pos.z;
            pos.w = ball->pos.w;
            Vec4 d = *FUN_0009575c(p->model) - pos;
            int frames = (int)(sqrtf(d.x * d.x + d.z * d.z) / speed);
            if (frames < 30)
                slow = false;
            else
                nearest = Min(frames, nearest);
            n--;
        }
    }
    if (unreachable) {
        if (Chance(MaxV(DAT_00397d64, FUN_0022492c(self)->outOfReach + FUN_002248ac(self)->outOfReach)))
            return 1;
    }
    if (slow) {
        float rate = MaxV(DAT_00397d68, FUN_0022492c(self)->slowBall + FUN_002248ac(self)->slowBall);
        float factor = nearest >= 60 ? 2.0f : 1.0f;
        if (Rand01() < factor * (0.01f * rate))
            return 1;
    }
    if (DAT_003e1e84->rally == 1 && self->side == ball->side) {
        float rate = 0.01f * MaxV(DAT_00397d6c, FUN_0022492c(self)->firstRally + FUN_002248ac(self)->firstRally);
        switch (DAT_003e19f0->player[DAT_003e1e84->server]->shot) {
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
    if (DAT_003e1e84->rally == 2) {
        if (Chance(MaxV(DAT_00397d70, FUN_0022492c(self)->secondRally + FUN_002248ac(self)->secondRally)))
            return 1;
    }
    return 0;
}
