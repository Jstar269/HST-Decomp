/* HSTMATCH module=hstp_trans_main.prx start=0x0009f648 end=0x0009ffbc symbol=FUN_0009f648 lang=c++ data=0x0037aa80 */
/* Reconstruction by an AI agent: port of title_pose_update_0009d11c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Idle motions of a player who stands or sits: picks the first motion at random, waits, plays a weighted random variation, returns to the base motion, and blinks. */

#define MODE_IDLE 23
#define MOTION_NONE -1
#define MOTION_STAND 228
#define MOTION_STAND_ALT 231
#define MOTION_SIT_LOW 234
#define MOTION_SIT_MIDDLE 238
#define MOTION_SIT_HIGH 242
#define MOTION_BLINK 226

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Random {
    unsigned seed;
    float Next()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (1.0f / 32768.0f) * (float)(seed >> 16 & 0x7fff);
    }
    int Below(float n) { return (int)(n * Next()); }
};

struct FaceMotion {
    char pad00[0x10];
    float length;                       /* 0x10 */
};

struct Face {
    char pad00[0xa4];
    FaceMotion *motion;                 /* 0xa4 */
    char pada8[0xc0 - 0xa8];
    unsigned char loop;                 /* 0xc0 */
    float speed;                        /* 0xc4 */
    float time;                         /* 0xc8 */
    float unkcc;
    float unkd0;                        /* 0xd0 */
    float Length() const { return motion ? motion->length : 0.0f; }
};

struct Motion {
    char pad00[8];
    float length;                       /* 0x08 */
};

struct Track {
    int id;                             /* 0x00 */
    Motion **motion;                    /* 0x04 */
    char pad08[0x10];
    float time;                         /* 0x18 */
    char pad1c[0x18];
    float Length() const { return motion ? (*motion)->length : 0.0f; }
};

struct Body {
    char pad00[0xf0];
    Track track[2];                     /* 0xf0 */
};

struct Model {
    char pad00[0x50];
    Face *face;                         /* 0x50 */
    char pad54[4];
    Body *body;                         /* 0x58 */
    int Motion(int i) const { return body ? body->track[i].id : MOTION_NONE; }
    float Time(int i) const { return body ? body->track[i].time : 0.0f; }
    float Length(int i) const { return body ? body->track[i].Length() : 0.0f; }
};

struct Profile {
    char pad00[0x24];
    unsigned char sex;                  /* 0x24 */
    char pad25[0x48 - 0x25];
    float height;                       /* 0x48 */
};

struct Player {
    char pad000[0x40];
    int step;                           /* 0x040 */
    int mode;                           /* 0x044 */
    char pad048[0x148 - 0x48];
    int slot;                           /* 0x148 */
    char pad14c[8];
    Profile *profile;                   /* 0x154 */
    char pad158[0x168 - 0x158];
    Random random;                      /* 0x168 */
    char pad16c[0x500 - 0x16c];
    int wait;                           /* 0x500 */
    int unk504;
    unsigned char sitting;              /* 0x508 */
    char pad509[7];
    Mat4 start;                         /* 0x510 */
    Mat4 matrix;                        /* 0x550 */
    char pad590[0x5bc - 0x590];
    Model *model;                       /* 0x5bc */
};

struct Game {
    char pad00[0x70];
    Player *player[4];                  /* 0x70 */
};

struct Court {
    char pad00[0x45];
    unsigned char unk45;                /* 0x45 */
    bool IsSingles() const { return unk45 != 0; }
};

struct Variation { int motion, weight; };

extern Game *DAT_003e19f0;
extern Court *DAT_003e1e84;
extern const int DAT_002cfd74[3];
extern const char DAT_0037aa74[];    /* "pc_locator", shared with 0x9cdf0 */

extern "C" {
Mat4 FUN_00056008(Body *, const char *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Motion *FUN_000584d0(Body *, int);
void FUN_000b53d0(Player *, float time1, int motion1, bool loop1, int motion2, bool loop2, float time2, bool extra, int flag1, int flag2, float blend);
const Mat4 *FUN_0009573c(Model *);
Mat4 FUN_000958c8(Model *, const char *);
bool FUN_00095a24(Model *, int);
bool FUN_000588b4(Body *, int);
void FUN_0005fe20(float, Face *, int);
void FUN_0005ff00(Face *, float);
}

/* Two postures, three variations each with a weight. */
static Variation variations[2][3] = {
    { { 228, 5 }, { 229, 3 }, { 230, 2 } },
    { { 234, 4 }, { 246, 4 }, { 247, 2 } },
};

inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }

extern "C" void FUN_0009f648(Player *self)
{
    switch (self->step) {
    case 0: {
        Mat4 locator = FUN_00056008(self->model->body, DAT_0037aa74);
        self->matrix.r3 += self->matrix.r2 * (0.049999997f * (100.0f * Length(locator.r0)));
        if (self->mode == MODE_IDLE) {
            self->matrix = self->start;
            int motion;
            int motion2 = MOTION_NONE;
            if (self->sitting) {
                int i = self->profile->sex == 1 ? self->random.Below(3.0f) : self->random.Below(2.0f);
                motion = DAT_002cfd74[i];
                if (self->profile->height <= 160.0f)
                    motion2 = motion + 1;
                else if (self->profile->height <= 180.0f)
                    motion2 = motion + 2;
                else
                    motion2 = motion + 3;
            } else {
                motion = self->random.Next() < 0.5f ? MOTION_STAND : MOTION_STAND_ALT;
            }
            float length = FUN_000584d0(self->model->body, motion)->length;
            float time = (float)(int)(length * self->random.Next());
            FUN_000b53d0(self, time, motion, true, motion2, true, time, true, 0, 0, 0.0f);
            if (self->sitting) {
                float y = FUN_0009573c(self->model)->r3.y;
                self->matrix.r3.y += y - FUN_000958c8(self->model, "Bip01Pelvis").r3.y;
            }
            self->wait = self->random.Below(30.0f);
            self->step++;
        }
        break;
    }
    case 1:
        if (--self->wait <= 0) {
            float length = self->model->Length(0);
            float time = self->model->Time(0);
            if (time >= length) {
                int total = 10;
                int sitting = self->sitting;
                bool doubles = !DAT_003e1e84->IsSingles();
                if (doubles && sitting) {
                    if (DAT_003e19f0->player[(self->slot + 2) % 4]->sitting)
                        total -= variations[sitting][2].weight;
                }
                int pick = (int)((float)total * self->random.Next());
                unsigned i;
                for (i = 0; i < 3; i++) {
                    pick -= variations[sitting][i].weight;
                    if (pick < 0)
                        break;
                }
                int motion = variations[sitting][i].motion;
                int change = 0;
                if (self->sitting) {
                    if (motion == MOTION_SIT_LOW)
                        motion = self->model->Motion(0);
                    if (motion != self->model->Motion(0))
                        change = 1;
                } else {
                    if (self->model->Motion(0) == MOTION_STAND_ALT)
                        motion += 3;
                }
                FUN_000b53d0(self, 0.0f, motion, false, self->model->Motion(1), true, 0.0f, true, change, 0, 20.0f);
                self->step++;
            }
        }
        break;
    case 2:
        if (FUN_00095a24(self->model, 0)) {
            if (!FUN_000588b4(self->model->body, 0)) {
                int motion;
                int change = 0;
                int motion2 = self->model->Motion(1);
                if (self->sitting) {
                    if (motion2 >= MOTION_SIT_LOW + 1 && motion2 <= MOTION_SIT_LOW + 3)
                        motion = MOTION_SIT_LOW;
                    else if (motion2 >= MOTION_SIT_MIDDLE + 1 && motion2 <= MOTION_SIT_MIDDLE + 3)
                        motion = MOTION_SIT_MIDDLE;
                    else
                        motion = MOTION_SIT_HIGH;
                    if (motion != self->model->Motion(0))
                        change = 1;
                } else {
                    int current = self->model->Motion(0);
                    if (current >= MOTION_STAND && current <= MOTION_STAND + 2)
                        motion = MOTION_STAND;
                    else
                        motion = MOTION_STAND_ALT;
                }
                FUN_000b53d0(self, 0.0f, motion, true, motion2, true, 0.0f, true, change, 0, 20.0f);
                self->wait = (int)(60.0f + 30.0f * self->random.Next());
                self->step--;
            }
        }
        break;
    }
    Face *face = self->model->face;
    if (face->time >= face->Length()) {
        if (self->random.Next() < 1.0f / 60.0f) {
            FUN_0005fe20(0.0f, self->model->face, MOTION_BLINK);
            self->model->face->loop = 0;
            FUN_0005ff00(self->model->face, 0.0f);
            self->model->face->unkd0 = self->model->face->speed;
        }
    }
}
