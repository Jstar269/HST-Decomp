/* HSTMATCH module=hstp_trans_main.prx start=0x0013d3b8 end=0x0013d6dc symbol=FUN_0013d3b8 lang=c++ */
/* Clone of src/eboot/shot_camera_setup_00131e00.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Set up the camera move of a shot: the camera's own first point, the first ball point and the ball point it ends at,
   with their times, the player it follows and whether that player is the opponent. */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Key {                  /* 32 bytes */
    int time;                 /* 0x00 */
    int unk04;
    int(Vec4::*unk08);
    Vec4 position;            /* 0x10 */
    Key() {}
};

struct KeyList {
    Key *data;                /* 0x00 */
    unsigned int count;       /* 0x04 */
    unsigned int capacity;    /* 0x08 */

    const Key &At(unsigned int i) const
    {
        if (i >= count)
            i = count - 1;
        return data[i];
    }
};

struct ShotPath {
    char pad000[0x23c];
    int kind;                 /* 0x23c */
    char pad240[0x26c - 0x240];
    KeyList camera;           /* 0x26c */
    KeyList ball;             /* 0x278 */
};

struct Player {
    char pad000[0x144];
    int side;                 /* 0x144 */
};

struct ActionQueue;

struct Court {
    char pad00[0x70];
    Player *players[6];       /* 0x70 */
    ShotPath *path;           /* 0x88 */
    char pad8c[0x9c - 0x8c];
    ActionQueue *actions;     /* 0x9c */
};

struct Match {
    char pad00[0x50];
    int server;               /* 0x50 */
    char pad54[0x84 - 0x54];
    bool replay;              /* 0x84 */
    char pad85[0x98 - 0x85];
    int hitter;               /* 0x98 */
    int side;                 /* 0x9c */
};

struct ShotCamera {
    char pad00[0x90];
    Key ball;                 /* 0x90 */
    int start;                /* 0xb0 */
    int length;               /* 0xb4 */
    char padb8[0xc0 - 0xb8];
    Vec4 eye;                 /* 0xc0 */
    Key target;               /* 0xd0 */
    char padf0[0xf1 - 0xf0];
    bool opponent;            /* 0xf1 */
    char padf2[0x130 - 0xf2];
    int player;               /* 0x130 */
};

extern "C" {
extern Court *DAT_003e19f0;
extern Match *DAT_003e1e84;
float fabsf(float);
int FUN_000e2454(Match *, int);
int FUN_000dfc24(Match *);
int FUN_00123318(ActionQueue *);
int FUN_00123394(ActionQueue *);
}

static inline void SetPosition(Vec4 &to, const Vec4 &from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = from.w;
}

static inline unsigned int First(unsigned int count)
{
    unsigned int i = 0;
    if (i >= count)
        i = count - 1;
    return i;
}
static inline void SetVec(Vec4 &v, float x, float y, float z, float w) { v.x = x; v.y = y; v.z = z; v.w = w; }

extern "C" void FUN_0013d3b8(ShotCamera *self)
{
    ShotPath *path = DAT_003e19f0->path;
    const unsigned int last = path->ball.count;
    KeyList *lists = &path->camera;
    const Key &k = lists[0].At(0);
    float w, z, y, x;
    x = k.position.x;
    y = k.position.y;
    z = k.position.z;
    w = k.position.w;
    Key ball = lists[1].data[First(last)];
    Key target;
    if (FUN_000e2454(DAT_003e1e84, -1) || DAT_003e1e84->replay || FUN_000dfc24(DAT_003e1e84) || self->opponent) {
        target = lists[1].At(0);
    } else {
        target = lists[1].At(last);
        const float x = target.position.x;
        const float z = target.position.z;
        if (!(fabsf(x) < 5.3f && fabsf(z) < 11.0f))
            target = ball;
    }
    self->start = FUN_00123318(DAT_003e19f0->actions);
    self->length = FUN_00123394(DAT_003e19f0->actions);
    SetVec(self->eye, x, y, z, w);
    self->ball.time = self->length + ball.time;
    SetPosition(self->ball.position, ball.position);
    self->target.time = self->length + target.time;
    SetPosition(self->target.position, target.position);
    self->player = DAT_003e1e84->hitter;
    if (self->player < 0)
        self->player = DAT_003e1e84->server;
    const int side = DAT_003e19f0->players[self->player]->side;
    self->opponent = path->kind == 12 && side != DAT_003e1e84->side;
}
