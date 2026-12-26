/* HSTMATCH module=hstp_trans_main.prx start=0x000b45fc end=0x000b4e20 symbol=FUN_000b45fc lang=c++ */
/* Reconstruction by an AI agent: port of smash_point_predict_000b1610.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Predicts the point where the player can smash a high ball: walks the ball's predicted path, keeps the nearest and
   the farthest point within reach above the head and publishes the middle; may also make a player shout. */
#pragma inline_depth(8)
#pragma exceptions off

#define CENTI 0.01f
#define SERVICE_LINE_Z (-6.4007998f)
#define NO_MIN_Z 3.40282347e+38f
#define STATE_NO_VOICE 7
#define VOICE_MINE 0x76
#define VOICE_YOURS 0x77

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

extern "C" {
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator*(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022478(&r, &a, &b); return r; }

struct PathPoint { char pad0[0x10]; Vec4 pos; };
struct PathBounce { int point; char pad4[0x20 - 4]; };

/* Array whose index is kept inside the used range. */
template <class T> struct ClampList {
    T *data;
    unsigned size;
    int unk8;
    int Count() { return size; }
    T &at(unsigned i) { if (i >= size) i = size - 1; return data[i]; }
};

struct BallPath {
    ClampList<PathPoint> points;    /* 0x00 */
    ClampList<PathBounce> bounces;  /* 0x0c */
};

struct Ball {
    char pad000[0x1d4];
    int bounces;            /* 0x1d4 */
    char pad1d8[0x26c - 0x1d8];
    BallPath path;          /* 0x26c */
};

struct CharaStats {
    char pad00[0x24];
    float standReach;       /* 0x24 in centimetres, like the others */
    char pad28[4];
    float sideReach;        /* 0x2c */
    char pad30[0xc];
    float jumpReach;        /* 0x3c */
};

struct Player {
    char pad000[0x3c];
    int state;              /* 0x3c */
    char pad040[0x148 - 0x40];
    int slot;               /* 0x148 */
    char pad14c[0x168 - 0x14c];
    unsigned seed;          /* 0x168 */
    char pad16c[0x1b4 - 0x16c];
    unsigned char remote;   /* 0x1b4 */
    char pad1b5[0x440 - 0x1b5];
    int level;              /* 0x440 */
    char pad444[0x580 - 0x444];
    Vec4 pos;               /* 0x580 */
    char pad590[0x10];
    Vec4 side;              /* 0x5a0 */
    float Rand()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (float)((seed >> 16) & 0x7fff) * (1.0f / 32768.0f);
    }
    Vec4 GetSide() { return side; }

};

struct Game {
    char pad00[0x70];
    Player *players[6];     /* 0x70 */
    Ball *ball;             /* 0x88 */
    char pad8c[0xa8 - 0x8c];
    void *sound;            /* 0xa8 */
};

struct Rule {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
};

extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern "C" bool DAT_003e19f8;
extern Vec4 DAT_003e1aa0;           /* the predicted point; w is 1 while it is valid */
extern float DAT_003ea5dc;

extern "C" {
Vec4 FUN_000aeb0c(Player *, const Vec4 &, const Vec4 &, float, float, int, int, int, int, unsigned char, int, int, int, int);
CharaStats *FUN_000b6e80(Player *);
float FUN_001709a0(CharaStats *, int);
void FUN_000b6da8(Player *, int, int);
void FUN_001c3e84(void *, Player *);
float fabsf(float);
}

inline void MulBy(Vec4 &a, const Vec4 &b) { FUN_00022478(&a, &a, &b); }

static inline bool IsRemote(Player *p) { return DAT_003e19f8 && p->remote; }

static inline bool IsInReach(float y, float lim)
{
    if (y > lim && y < 0.0f)
        return true;
    return false;
}

static inline bool NeedsJump(Player *self, float y)
{
    if (y > -(CENTI * FUN_000b6e80(self)->jumpReach) &&
        !IsInReach(y, -(CENTI * FUN_000b6e80(self)->standReach)) && y < 0.0f)
        return true;
    return false;
}

static inline bool IsSmashHeight(Player *self, const Vec4 &point, const Vec4 &ground)
{
    Vec4 d = point - ground;
    float skill = CENTI * FUN_001709a0(FUN_000b6e80(self), self->level);
    bool near = fabsf(d.x) < (1.0f - skill) * (CENTI * FUN_000b6e80(self)->sideReach);
    if (near && NeedsJump(self, d.y))
        return true;
    return false;
}

static inline void Shout(Player *self, Player *speaker, int voice)
{
    if (self->state != STATE_NO_VOICE)
        FUN_000b6da8(speaker, voice, 1);
}

extern "C" void FUN_000b45fc(Player *self, int shout, int kind, int phase)
{
    DAT_003e1aa0.w = 0.0f;
    Ball *ball = DAT_003e19f0->ball;
    if ((phase == 0 && kind == 2) || phase == 11 || phase == 12 || (phase != 1 && ball->bounces == 1)) {
        if (ball->bounces <= 1) {
            BallPath &path = ball->path;
            if (path.bounces.Count() > 1) {
                int first, last;
                if (ball->bounces == 0) {
                    first = 1;
                    last = path.bounces.at(0).point;
                } else {
                    first = path.bounces.at(0).point + 1;
                    last = path.bounces.at(1).point;
                }
                float minZ = NO_MIN_Z;
                float maxZ = -NO_MIN_Z;
                bool found = false;
                Vec4 point, ground, nearest, farthest;
                for (int i = first; i < last; i++) {
                    if (path.points.at(i).pos.y > path.points.at(i - 1).pos.y) {
                        point = path.points.at(i).pos * self->GetSide();
                        if (point.z < 0.0f) {
                            ground = point;
                            ground.y = 0.0f;
                            if (!found) {
                                Vec4 ahead = point + Vec4(0.0f, 0.0f, 1.0f, 0.0f);
                                Vec4 aim = FUN_000aeb0c(self, point, ahead, 0.0f, 0.0f, 0, 2, 0, 1, 1, 0, 0, 0, 0);
                                if (aim.z >= 0.0f)
                                found = true;
                            }
                            if (IsSmashHeight(self, point, ground)) {
                                if (minZ > point.z) {
                                    minZ = point.z;
                                    nearest = ground;
                                }
                                if (maxZ < point.z) {
                                    maxZ = point.z;
                                    farthest = ground;
                                }
                            }
                        }
                    }
                }
                if (found && minZ <= maxZ) {
                    DAT_003e1aa0 = (nearest + farthest) * 0.5f;
                    DAT_003e1aa0.z -= CENTI * DAT_003ea5dc;
                    bool said = false;
                    if (shout && !IsRemote(self) && DAT_003e1aa0.z >= SERVICE_LINE_Z) {
                        Vec4 d = DAT_003e1aa0 - self->pos;
                        if (d.x * d.x + d.z * d.z <= 4.0f) {
                            if (DAT_003e1e84->singles) {
                                if (self->Rand() < 0.5f) {
                                    said = true;
                                    Shout(self, self, VOICE_MINE);
                                }
                            } else if (self->Rand() < 0.3f) {
                                said = true;
                                Shout(self, self, VOICE_MINE);
                            } else {
                                Player *partner = DAT_003e19f0->players[(self->slot + 2) % 4];
                                if (!IsRemote(partner)) {
                                    said = true;
                                    Shout(self, partner, VOICE_YOURS);
                                }
                            }
                        }
                    }
                    MulBy(DAT_003e1aa0, self->GetSide());
                    DAT_003e1aa0.w = 1.0f;
                    if (shout && !said)
                    FUN_001c3e84(DAT_003e19f0->sound, self);
                }
            }
        }
    }
}
