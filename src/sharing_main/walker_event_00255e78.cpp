/* HSTMATCH module=hstp_trans_main.prx start=0x00255e78 end=0x00256484 symbol=FUN_00255e78 lang=c++ */
/* Reconstruction by an AI agent: port of walker_event_00245c70.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `now` and `mark` are set again for the second comparison of frames, and `span` for the second part; `opt_strength_reduction off`. */
#pragma opt_strength_reduction off

typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct PointList {
    Vec4 **data;
    unsigned size;
    unsigned Size() const { return size; }
    Vec4 *&operator[](unsigned i) { return data[i]; }
};

/* A figure that walks along a list of points and reacts to the events of the match. */
struct Walker {
    char pad000[0x3c];
    u8 seen;               /* 0x03c */
    u8 wasSeen;            /* 0x03d */
    char pad03e[2];
    int unk40;             /* 0x040 */
    int tries;             /* 0x044 */
    char pad048[4];
    int endFrame;          /* 0x04c */
    int count;             /* 0x050 */
    char pad054[0x260 - 0x54];
    int kind;              /* 0x260 */
    char pad264[4];
    u8 roll;               /* 0x268 */
    char pad269[0x2a0 - 0x269];
    PointList points;      /* 0x2a0 */
    char pad2a8[4];
    int mode;              /* 0x2ac */
    char pad2b0[0x2b8 - 0x2b0];
    float speed;           /* 0x2b8 */
    char pad2bc[0x2c8 - 0x2bc];
    int step;              /* 0x2c8 frames into the current part */
    int point;             /* 0x2cc */
    int startFrame;        /* 0x2d0 */
    int startPoint;        /* 0x2d4 */
    int sound[2];          /* 0x2d8 */
    int position;          /* 0x2e0 */
    int advance;           /* 0x2e4 */
    char pad2e8[0x300 - 0x2e8];
    u8 unk300;             /* 0x300 */
    char pad301[0x324 - 0x301];
    int unk324;            /* 0x324 */
    u8 unk328;             /* 0x328 */
    char pad329;
    u8 unk32a;             /* 0x32a */
};

struct MatchClock {
    char pad00[0x58];
    int frame;             /* 0x58 */
};

struct Manager {
    char pad00[0x9c];
    MatchClock *clock;     /* 0x9c */
};

struct Game {
    char pad0000[0x1360];
    int seed;              /* 0x1360 */
};

struct SoundPlayer;

extern "C" {
extern const int DAT_003a1004;   /* 0 */
extern SoundPlayer DAT_003eaad8;
extern Manager *DAT_003e19f0;
extern Game *DAT_003e95e0;
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
int FUN_001c0010(SoundPlayer *, int);
void FUN_001c0018(SoundPlayer *, int *);
void FUN_00255d0c(Walker *);
}

static inline Vec4 Sub(const Vec4 *a, const Vec4 *b)
{
    Vec4 r;
    FUN_0002245c(&r, a, b);
    return r;
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    Vec4 d = Sub(a, b);
    return FUN_00022e6c(FUN_00022500(&d, &d));
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

static inline int Random(void)
{
    Game *game = DAT_003e95e0;
    game->seed = game->seed * 0x343fd + 0x269ec3;
    return (game->seed >> 16) & 0x7fff;
}

static inline void StopSounds(Walker *self)
{
    if (FUN_001c0010(&DAT_003eaad8, self->sound[0]))
        FUN_001c0018(&DAT_003eaad8, &self->sound[0]);
    if (FUN_001c0010(&DAT_003eaad8, self->sound[1]))
        FUN_001c0018(&DAT_003eaad8, &self->sound[1]);
}

/* Reacts to an event of the match. */
extern "C" int FUN_00255e78(Walker *self, int event)
{
    int now, mark;
    switch (event) {
    case 0:
        break;
    case 1:
        break;
    case 4:
        self->unk300 = 1;
        break;
    case 8:
        self->unk32a = 0;
        StopSounds(self);
        if (self->roll) {
            self->tries++;
            self->seen |= Random() % 100 < self->tries * 20;
            self->roll = 0;
            if (self->seen) {
                self->tries = 0;
                FUN_00255d0c(self);
            }
        }
        if (self->count > 0) {
            if (self->kind == 43) {
                self->count = 0;
                self->seen = 1;
                self->point = 1;
                self->startFrame = 0;
            } else {
                self->seen = 0;
            }
        }
        self->wasSeen = self->seen;
        self->position += self->advance;
        if (self->mode == 4 || self->mode == 5 || self->mode == 7) {
            self->endFrame = -1;
            if (self->unk40 == 1 || self->kind != 13)
                self->count = 0;
            self->seen = 1;
            if (self->mode == 7)
                FUN_00255d0c(self);
        }
        if (self->unk324 == 1)
            self->unk324 = 2;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 22:
    case 14:
        StopSounds(self);
        now = DAT_003e19f0->clock->frame;
        mark = self->endFrame;
        if (now < mark) {
            if (self->wasSeen) {
                FUN_00255d0c(self);
                self->seen = 1;
                self->wasSeen = self->seen;
            }
        }
        if (self->mode == 6) {
            float length = 0.0f;
            int parts = 0;
            for (unsigned i = 1; i < self->points.Size() - 1; i++) {
                int next = i + 1;
                length += Distance(self->points[next], self->points[i]);
                parts++;
            }
            float mean = length / parts;
            int span; /* frames for one part, there and back */
            span = mean / self->speed;
            span *= 2;
            now = DAT_003e19f0->clock->frame;
            mark = self->startFrame;
            int frame = mark + now;
            self->point = Max(self->startPoint + frame / span, DAT_003a1004);
            unsigned at = self->point % self->points.Size();
            if (at == 0)
                at = 1;
            float part;
            if (at != self->points.Size() - 1)
                part = Distance(self->points[at + 1], self->points[at]);
            else
                part = Distance(self->points[1], self->points[at]);
            span = part / self->speed;
            span *= 2;
            self->step = frame % span;
        }
        if (event == 14 && self->kind == 36 && self->unk324 == 1) {
            FUN_00255d0c(self);
            self->unk324 = 0;
        }
        break;
    case 13:
        break;
    case 16:
        self->unk328 = 1;
    case 18:
        StopSounds(self);
        self->unk300 = 0;
        break;
    case 24:
        FUN_00255d0c(self);
        self->count = 0;
        break;
    case 17:
        self->unk328 = 0;
        break;
    }
    return 0;
}
