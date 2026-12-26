/* HSTMATCH module=EBOOT.BIN start=0x0024bd80 end=0x0024ce70 symbol=FUN_0024bd80 lang=c++ data=0x002fbd1c */
/* Reconstruction by an AI agent from the disassembly; NOT exact: 13 of 1,084 words (retail keeps state, server, game and court in t0-t2 and never uses a1-a3 before the first call); names and types await human review. */
/* One frame of a court passer-by (runner, swallow, wolf, dolphin, jet ...): waits for a rally in which it may appear,
   then moves along its line or curve with its sound, and waits again at the end. */

#pragma inline_depth(8)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d);
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

enum { FLYER_WAIT = 1, FLYER_RUN = 2 };

/* Kinds, named after the sound each one plays. */
enum {
    FLYER_0, FLYER_DOLPHIN, FLYER_WOLF, FLYER_3, FLYER_RUNNER, FLYER_FLYING, FLYER_6, FLYER_7, FLYER_SWALLOW, FLYER_9,
    FLYER_10, FLYER_CREATURE, FLYER_JET
};

struct ModelResource {
    char pad00[8];
    float length;           /* 0x08 */
};

/* One motion track of a model. */
struct Track {
    ModelResource **motion; /* 0x00 */
    char pad04[0x10 - 4];
    float frame;            /* 0x10 */
    char pad14[0x34 - 0x14];
};

struct FlyerModel {
    char pad000[0x30];
    Mat4 place;             /* 0x030 */
    char pad070[0xc0 - 0x70];
    unsigned char loop;     /* 0x0c0 */
    float speed;            /* 0x0c4 */
    char pad0c8[0xd0 - 0xc8];
    float speedBefore;      /* 0x0d0 */
    char pad0d4[0xf4 - 0xd4];
    Track track[1];         /* 0x0f4 */
    char pad128[0x158 - 0x128];
    int firstTrack;         /* 0x158 */
    volatile int lastTrack; /* 0x15c */
    Mat4 *pose;             /* 0x160 */
    char pad164[0x1b0 - 0x164];
    bool IsDone() const;
    void SetPose(int bone, Mat4 m) { pose[bone] = m; }
};

inline bool FlyerModel::IsDone() const
{
    for (int i = firstTrack; i <= lastTrack; i++)
        if (track[i].frame < (track[i].motion != 0 ? (*track[i].motion)->length : 0.0f))
            return false;
    return true;
}

struct Flyer {
    char pad000[0x3c];
    int state;              /* 0x03c FLYER_ */
    char pad040[0x50 - 0x40];
    FlyerModel model;       /* 0x050 */
    int lastServe;          /* 0x200 */
    char pad204[4];
    int lastRally;          /* 0x208 */
    int kind;               /* 0x20c */
    Vec4 from;              /* 0x210 */
    Vec4 to;                /* 0x220 */
    Vec4 pos;               /* 0x230 */
    int waited;             /* 0x240 */
    int frame;              /* 0x244 */
    unsigned char changed;  /* 0x248 */
    char pad249[0x258 - 0x249];
    int bone[3];            /* 0x258 */
    int sound;              /* 0x264 */
    unsigned char asked;    /* 0x268 */
    char pad269[3];
    int poseA;              /* 0x26c */
    int poseB;              /* 0x270 */
    void SetState(int newState)
    {
        if (state != newState) {
            state = newState;
            changed = 1;
        }
    }
};

struct Court {
    char pad000[0x22c];
    int phase;              /* 0x22c */
    char pad230[4];
    int server;             /* 0x234 */
    char pad238[0x2f4 - 0x238];
    float ballY;            /* 0x2f4 */
};

struct Match {
    char pad00[0x58];
    int serve;              /* 0x58 */
};

struct Player {
    char pad000[0x4e8];
    int unk4e8;             /* 0x4e8 */
};

struct Game {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x70 - 0x40];
    Player *player[6];      /* 0x70 */
    Court *court;           /* 0x88 */
    char pad8c[0x9c - 0x8c];
    Match *match;           /* 0x9c */
};

struct Random {
    char pad0000[0x1360];
    unsigned seed;          /* 0x1360 */
};

/* Hermite curve: its basis times the two ends and their tangents. */
struct Curve {
    Mat4 coefficients;
    const Mat4 *basis;
    Curve();
    void Set(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetEnds(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetRows(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetMore(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void Eval(Vec4 *out, float t) const;
};

enum { GAME_MODE_7 = 7, PHASE_RALLY = 4, SCALE_POSE = 100 };

extern "C" {
extern Game *DAT_003386b0;
extern Random *DAT_003402a0;
extern char DAT_0034179c[];
extern const Mat4 DAT_002c0ef0;
extern const Mat4 DAT_002bc410;
extern float DAT_002fbc58[];
extern int DAT_002fbc8c[];

Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_00057b58(float, FlyerModel *, int, int);
void FUN_00058ddc(FlyerModel *, int, int);
void FUN_00058ec4(float, FlyerModel *, int);
void FUN_00058f38(float, FlyerModel *, int);
void FUN_0005f110(FlyerModel *, float);
void FUN_00059084(FlyerModel *, int);
bool FUN_001b1f7c(void *, int);
int FUN_001b28f0(void *, const char *);
void FUN_001b2218(void *, int *, const Vec4 *, int, int);
void FUN_0024ce70(Flyer *);
void FUN_000e74d4(Mat4 *, const Mat4 *, const Mat4 &);
Mat4 FUN_00055240(FlyerModel *, int);
void FUN_00055044(FlyerModel *, const Mat4 *);
Mat4 FUN_0001d998(const Vec4 *);
void FUN_0005922c(FlyerModel *);
void FUN_00059174(FlyerModel *);
void FUN_0005f0d8(FlyerModel *);
void FUN_000550c8(FlyerModel *, const Vec4 *);
void FUN_0024bd80(Flyer *);
}

inline Curve::Curve() : basis(&DAT_002c0ef0) {}

inline void Curve::SetRows(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    FUN_000e74d4(&coefficients, basis, Mat4(from, to, start, end));
}

inline void Curve::SetEnds(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetRows(from, to, start, end);
}

inline void Curve::SetMore(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetEnds(from, to, start, end);
}

inline void Curve::Set(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetMore(from, to, start, end);
}

inline void Curve::Eval(Vec4 *out, float t) const
{
    Vec4 powers;
    powers.w = 1.0f;
    powers.z = t;
    powers.y = t * t;
    powers.x = powers.y * t;
    FUN_00022548(out, &coefficients, &powers);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { Vec4 r = a + b; a = r; return a; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline Vec4 operator/(const Vec4 &a, float s) { return a * (1.0f / s); }
inline Vec4 &operator*=(Vec4 &a, const Vec4 &b) { FUN_00022450(&a, &a, &b); return a; }

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

static inline int Rand(void)
{
    Random *g = DAT_003402a0;
    unsigned s = g->seed * 0x343fd + 0x269ec3;
    g->seed = s;
    return (s >> 16) & 0x7fff;
}

static inline void SetLoop(FlyerModel *model, unsigned char loop)
{
    FUN_00058ddc(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(FlyerModel *model, float speed)
{
    FUN_00058ec4(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(FlyerModel *model)
{
    FUN_00059084(model, -1);
    model->speedBefore = model->speed;
}

/* Keeps a sound playing at a place. */
static inline void FollowSound(int *sound, const char *name, const Vec4 *pos)
{
    if (!FUN_001b1f7c(DAT_0034179c, *sound)) {
        *sound = FUN_001b28f0(DAT_0034179c, name);
        FUN_001b2218(DAT_0034179c, sound, pos, 0, 0);
    } else {
        FUN_001b2218(DAT_0034179c, sound, pos, 0, 0);
    }
}

static inline void Finish(Flyer *self)
{
    self->SetState(FLYER_WAIT);
    self->pos = self->from;
    FUN_000550c8(&self->model, &self->from);
}

void FUN_0024bd80(Flyer *self)
{
    switch (self->state) {
    case 0:
        self->SetState(FLYER_WAIT);
        break;
    case FLYER_WAIT: {
        int server = DAT_003386b0->court->server;
        self->changed = 0;
        if ((self->kind == FLYER_DOLPHIN || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) && self->asked) {
            self->SetState(FLYER_RUN);
            self->waited = 0;
            self->frame = 0;
            self->asked = 0;
        }
        Game *game = DAT_003386b0;
        if (game->court->phase == PHASE_RALLY && server != self->lastRally && game->player[server]->unk4e8 != 1) {
            self->lastRally = game->court->server;
            int chance = (int)(10000.0 * (0.00375 * self->waited));
            if (DAT_003386b0->court->ballY < -2.5f && self->kind == FLYER_10)
                chance = 10000;
            else if (self->kind == FLYER_10)
                chance = 0;
            int roll = Rand() % 100000;
            if ((DAT_003386b0->mode != GAME_MODE_7 && roll < chance)
                || (DAT_003386b0->mode == GAME_MODE_7 && self->lastServe == DAT_003386b0->match->serve)) {
                self->SetState(FLYER_RUN);
                self->waited = 0;
                self->frame = 0;
                if (DAT_003386b0->mode != GAME_MODE_7)
                    self->lastServe = DAT_003386b0->match->serve;
            }
        }
        break;
    }
    case FLYER_RUN: {
        Vec4 dir = self->to - self->from;
        dir = Normalize(dir);
        if (self->changed) {
            FUN_00057b58(0.0f, &self->model, 0, 0);
            SetSpeed(&self->model, 1.0f);
            if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
                || self->kind == FLYER_CREATURE || self->kind == FLYER_JET)
                SetLoop(&self->model, 0);
            else
                SetLoop(&self->model, 1);
            FUN_00058f38(0.0f, &self->model, -1);
            FUN_0005f110(&self->model, 0.0f);
            KeepSpeed(&self->model);
        }
        if (self->kind == FLYER_RUNNER) {
            FollowSound(&self->sound, "court_ranner", &self->pos);
        } else if (self->kind == FLYER_SWALLOW) {
            FollowSound(&self->sound, "court_swallow", &self->pos);
        } else if (self->kind == FLYER_FLYING) {
            if (self->changed)
                FollowSound(&self->sound, "court_flying1", &self->pos);
        } else if (self->kind == FLYER_WOLF) {
            if (self->changed) {
                int sound = FUN_001b28f0(DAT_0034179c, "court_wolf1");
                FUN_001b2218(DAT_0034179c, &sound, &self->pos, 0, 0);
            }
            FollowSound(&self->sound, "court_wolf2", &self->pos);
        }
        FUN_0024ce70(self);
        if (self->kind == FLYER_SWALLOW || self->kind == FLYER_FLYING || self->kind == FLYER_0
            || self->kind == FLYER_10) {
            Curve curve;
            dir = self->to - self->from;
            dir.y = 4.0f;
            Vec4 start = Normalize(dir) * DAT_002fbc58[self->kind];
            dir = self->to - self->from;
            dir.y = -4.0f;
            Vec4 end = Normalize(dir) * DAT_002fbc58[self->kind];
            curve.Set(self->from, self->to, start, end);
            curve.Eval(&self->pos, (float)self->frame / (float)DAT_002fbc8c[self->kind]);
        } else if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
                   || self->kind == FLYER_10 || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) {
            if (self->kind == FLYER_DOLPHIN) {
                if (self->model.track[0].frame == 5.0f) {
                    int sound = FUN_001b28f0(DAT_0034179c, "court_dolphin1");
                    FUN_001b2218(DAT_0034179c, &sound, &FUN_00055240(&self->model, self->bone[0]).r3, 0, 0);
                }
                if (self->model.track[0].frame == 44.0f) {
                    int sound = FUN_001b28f0(DAT_0034179c, "court_dolphin2");
                    FUN_001b2218(DAT_0034179c, &sound, &FUN_00055240(&self->model, self->bone[1]).r3, 0, 0);
                }
                self->pos.x = 0.0f;
                self->pos.y = 0.0f;
                self->pos.z = 21.50769f;
                self->pos.w = 1.0f;
            } else {
                self->pos.x = 0.0f;
                self->pos.y = 0.0f;
                self->pos.z = 0.0f;
                self->pos.w = 1.0f;
            }
            if (self->kind == FLYER_CREATURE) {
                if (self->changed) {
                    int sound = FUN_001b28f0(DAT_0034179c, "creature_01");
                    FUN_001b2218(DAT_0034179c, &sound, &self->model.place.r3, 0, 0);
                }
            } else if (self->kind == FLYER_JET) {
                if (self->changed) {
                    int sound = FUN_001b28f0(DAT_0034179c, "court_jet");
                    FUN_001b2218(DAT_0034179c, &sound, &self->model.place.r3, 0, 0);
                }
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            dir.w = 1.0f;
        } else {
            self->pos += dir * DAT_002fbc58[self->kind] / 30.0f;
        }
        if (self->kind == FLYER_FLYING) {
            FUN_00055044(&self->model, &DAT_002bc410);
            Mat4 m;
            m = FUN_0001d998(&dir);
            m.r3 = self->pos * (float)SCALE_POSE;
            m.r0 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
            m.r1 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
            m.r2 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
            m.r3 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
            Mat4 pose = m;
            self->model.pose[self->poseA] = pose;
            Mat4 shadow = DAT_002bc410;
            shadow.r3 = self->pos * (float)SCALE_POSE;
            shadow.r3.x = -shadow.r3.x;
            shadow.r3.y = 10.0f;
            pose = shadow;
            self->model.pose[self->poseB] = pose;
            FUN_0005922c(&self->model);
        } else {
            Mat4 m;
            m = FUN_0001d998(&dir);
            m.r3 = self->pos;
            FUN_00055044(&self->model, &m);
        }
        self->frame++;
        self->changed = 0;
        FUN_00059174(&self->model);
        FUN_0005f0d8(&self->model);
        if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
            || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) {
            if (self->model.IsDone())
                Finish(self);
        } else if (DAT_002fbc8c[self->kind] < self->frame) {
            Finish(self);
        }
        break;
    }
    }
}
