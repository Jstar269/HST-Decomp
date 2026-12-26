/* HSTMATCH module=hstp_trans_main.prx start=0x0009eefc end=0x0009f31c symbol=FUN_0009eefc lang=c++ */
/* Reconstruction by an AI agent: port of player_point_reset_0009c9d0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Prepares a player for the next point: clears the stroke state, draws the idle delay and puts the player at the server's, the partner's or the receiver's start position. */
#define PLAYER_COUNT 4
#define SOUND_NONE 0xd0

#define BASELINE_Z -12.287199f
#define NET_Z -2.9717999f
#define SHORT_Z -4.8f
#define RECEIVE_X 3.7033198f
#define SHORT_X 1.4f
#define PARTNER_X 2.8803599f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct ModelSet;

struct PlayerBody {
    char pad000[0x144];
    int side;                       /* 0x144 */
    int slot;                       /* 0x148 bit 1: second player of a pair */
    char pad14c[0x1c];
    int seed;                       /* 0x168 */
    char pad16c[0x294];
    unsigned char serving;          /* 0x400 */
    char pad401[3];
    float serve_x;                  /* 0x404 */
    unsigned char at_baseline;      /* 0x408 */
    char pad409[0xf];
    unsigned char unk418;           /* 0x418 */
    unsigned char unk419;           /* 0x419 */
    char pad41a[2];
    int unk41c;                     /* 0x41c */
    int unk420;                     /* 0x420 */
    int unk424;                     /* 0x424 */
    char pad428[0x34];
    int unk45c;                     /* 0x45c */
    char pad460[0x20];
    unsigned char unk480;           /* 0x480 */
    char pad481[0x4b];
    unsigned char unk4cc;           /* 0x4cc */
    unsigned char unk4cd;           /* 0x4cd */
    char pad4ce;
    unsigned char unk4cf;           /* 0x4cf */
    unsigned char unk4d0;           /* 0x4d0 */
    unsigned char unk4d1;           /* 0x4d1 */
    char pad4d2[2];
    int unk4d4;                     /* 0x4d4 */
    unsigned char unk4d8;           /* 0x4d8 */
    unsigned char unk4d9;           /* 0x4d9 */
    unsigned char unk4da;           /* 0x4da */
    char pad4db;
    int unk4dc;                     /* 0x4dc */
    unsigned char unk4e0;           /* 0x4e0 */
    char pad4e1[0xb];
    int unk4ec;                     /* 0x4ec */
    int idle_delay;                 /* 0x4f0 */
    char pad4f4[0x5c];
    Mat4 place;                     /* 0x550 */
    Vec4 start;                     /* 0x590 */
    Vec4 facing;                    /* 0x5a0 */
    unsigned char unk5b0[4];        /* 0x5b0 */
    int last_sound;                 /* 0x5b4 */
    char last_sound_flag;           /* 0x5b8 */
    signed char unk5b9;             /* 0x5b9 */
    char pad5ba[2];
    ModelSet *model;                /* 0x5bc */
};

struct PlayerTable {
    char pad00[0x70];
    PlayerBody *player[PLAYER_COUNT];   /* 0x70 */
};

struct PointState {
    char pad00[0x45];
    unsigned char unk45;            /* 0x45 */
    char pad46[2];
    int facing;                     /* 0x48 */
    char pad4c[4];
    int server;                     /* 0x50 slot of the server */
    char pad54[4];
    int court_side;                 /* 0x58 1 or -1 */
};

struct RallyFlags {
    signed char unk0 : 1;
    signed char unk1 : 2;
};

extern RallyFlags DAT_003e1a90;
extern PointState *DAT_003e1e84;
extern PlayerTable *DAT_003e19f0;
extern const Mat4 DAT_002cc260;

extern "C" {
void FUN_00095b54(ModelSet *, const Vec4 *);
void FUN_00095ba0(ModelSet *, const Vec4 *);
}

static inline void SetVelocity(ModelSet *model, const Vec4 &v) { FUN_00095b54(model, &v); }
static inline void SetSpin(ModelSet *model, const Vec4 &v) { FUN_00095ba0(model, &v); }

static inline float RandomTo(int &seed, float limit)
{
    seed = seed * 0x343fd + 0x269ec3;
    return limit * (3.0517578e-05f * (float)(unsigned)((seed >> 16) & 0x7fff));
}

static inline float Mirror(float x, float sign) { return sign * x; }

extern "C" void FUN_0009eefc(PlayerBody *self, int second)
{
    DAT_003e1a90.unk1 = 3;

    int server = DAT_003e1e84->server;
    float court = (float)DAT_003e1e84->court_side;
    float facing = (float)DAT_003e1e84->facing;
    int side = DAT_003e19f0->player[server]->side;

    self->serving = server == self->slot && !second;
    self->at_baseline = 0;
    self->unk418 = 0;
    self->unk419 = 0;
    self->unk41c = 0;
    self->unk420 = 0;
    self->unk424 = 0;
    self->unk4d8 = 0;
    self->unk4d9 = 0;
    self->unk4e0 = 0;
    self->unk45c = 0;
    self->unk4cf = 0;
    self->unk4d0 = 0;
    self->unk4d1 = 0;
    self->unk4d4 = 0;
    self->unk4ec = 60;
    unsigned i = 0;
    do {
        self->unk5b0[i] = 0;
    } while (++i < 2);
    self->last_sound = SOUND_NONE;
    self->unk5b9 = -1;
    self->unk4da = 0;
    self->unk4dc = -1;
    self->unk480 = 0;
    self->unk4cc = 0;
    self->unk4cd = 0;
    self->idle_delay = (int)RandomTo(self->seed, 30.0f);

    if (self->side == 0) {
        self->facing.x = facing;
        self->facing.y = 1.0f;
        self->facing.z = facing;
        self->facing.w = 1.0f;
    } else {
        self->facing.x = -facing;
        self->facing.y = 1.0f;
        self->facing.z = -facing;
        self->facing.w = 1.0f;
    }
    float sign = 1.0f;
    self->place = DAT_002cc260;

    if (side == self->side || second) {
        if (server == self->slot || (second && (self->slot & 2) == (server & 2))) {
            self->place.r3.x = Mirror(self->serve_x, court);
            self->place.r3.z = BASELINE_Z;
        } else {
            self->place.r3.x = Mirror(PARTNER_X, -court);
            self->place.r3.z = NET_Z;
        }
    } else if (DAT_003e1e84->unk45) {
        self->place.r3.x = Mirror(RECEIVE_X, court);
        self->place.r3.z = BASELINE_Z;
        self->at_baseline = 1;
    } else {
        float across;
        if (!(self->slot & 2)) {
            across = court * sign;
        } else {
            sign = -1.0f;
            across = court * sign;
        }
        if (across > 0.0f) {
            self->place.r3.x = Mirror(RECEIVE_X, sign);
            self->place.r3.z = BASELINE_Z;
        } else {
            self->place.r3.x = SHORT_X * sign;
            self->place.r3.z = SHORT_Z;
        }
        self->at_baseline = across > 0.0f;
    }

    self->start = self->place.r3;
    SetVelocity(self->model, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
    SetSpin(self->model, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
}
