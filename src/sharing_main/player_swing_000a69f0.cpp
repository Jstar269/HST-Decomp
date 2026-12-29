/* HSTMATCH module=hstp_trans_main.prx start=0x000a69f0 end=0x000a9cb0 symbol=FUN_000a69f0 lang=c++ */
/* Reconstruction by an AI agent: port of player_swing_000a4220.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the list of people counts in unsigned, the sum of the targets takes its number from a local; exact match verified; names and types await human review. */
/* One step of a stroke: counts how long a player runs, takes the button of a shot, chooses the kind of the shot and its
   motion from where the ball will be, hits the ball when the racket meets it, and ends the motion. */
#pragma inline_depth(8)
#include "hst/stat_calc.h"
#include "hst/step_input.h"

#define CENTI 0.01f
#define FRAME_RATE 30.0f
#define STEP_TIME (1.0f / FRAME_RATE)
#define RANDOM_MASK 0xfffff800
#define RANDOM_UNIT (1.0f / 2147483648.0f)
#define RADIAN (3.1415927f / 180.0f)
#define ANGLE_15 0.2617994f
#define ANGLE_50 (50.0f * RADIAN)
#define PLAYER_COUNT 4
#define MOTION_NONE (-1)
#define SHRT_MAX 32767
#define STATE_SCENE 7
#define BALL_FLYING 4
#define SERVICE_LENGTH (7.0f * 0.9144f)
#define COURT_LENGTH (13.0f * 0.9144f)
#define HALF_WIDTH (4.5f * 0.9144f)
#define SOUND_NEAR_LINE 201
#define SKILL_1 1
#define SKILL_3 3
#define SKILL_11 11
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

/* Button of a shot */
enum { SHOT_BUTTON_TYPE_FLAT, SHOT_BUTTON_TYPE_SLICE, SHOT_BUTTON_TYPE_LOB, SHOT_BUTTON_TYPE_NUM };

/* Kinds of a shot; the names of most of them are not known. */
enum {
    SHOT_STROKE,
    SHOT_SERVE,
    SHOT_SMASH,
    SHOT_KIND_3,
    SHOT_KIND_4,
    SHOT_KIND_5,
    SHOT_KIND_6,
    SHOT_KIND_7,
    SHOT_KIND_8,
    SHOT_KIND_9,
    SHOT_KIND_10,
    SHOT_SPECIAL,
    SHOT_NET,
    SHOT_AUTO_TYPE_NUM
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator*(const Vec4 &o) const;
    Vec4 operator*(float s) const;
    Vec4 operator+(const Vec4 &o) const;
    Vec4 operator-(const Vec4 &o) const;
    Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
    Vec4 &operator+=(const Vec4 &o);
    Vec4 &operator-=(const Vec4 &o);
    Vec4 Normalized() const;
    void Normalize();
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Vec4 Row0() const { return r0; }
    Vec4 Row2() const { return r2; }
    void StraightenUp(const Vec4 &pos);
};

struct Clip {
    char pad00[8];
    float length;           /* 0x08 */
};

struct Track {
    char pad000[0xf0];
    int motion;             /* 0x0f0 */
    Clip **clip;            /* 0x0f4 */
    char pad0f8[0x104 - 0xf8];
    float last;             /* 0x104 */
    float frame;            /* 0x108 */
    float Length() const { return clip ? (*clip)->length : 0.0f; }
};

struct Model {
    char pad00[0x58];
    Track *track;           /* 0x58 */
    int Motion() const { return track ? track->motion : MOTION_NONE; }
    float Frame() const { return track ? track->frame : 0.0f; }
    float LastFrame() const { return track ? track->last : 0.0f; }
    float Length() const { return track ? track->Length() : 0.0f; }
    float Rest() const
    {
        float at = LastFrame();
        return Length() - at;
    }
};

struct Player {
    char pad000[0x144];
    int team;               /* 0x144 */
    int slot;               /* 0x148 */
    char pad14c[0x150 - 0x14c];
    int hand;               /* 0x150 */
    StatMod *mod;           /* 0x154 */
    char pad158[0x418 - 0x158];
    unsigned char swingWanted;  /* 0x418 */
    unsigned char swinging; /* 0x419 */
    char pad41a[2];
    int runFrames;          /* 0x41c */
    int framesToHit;        /* 0x420 */
    int framesLeft;         /* 0x424 */
    char pad428[0x438 - 0x428];
    float effort;           /* 0x438 */
    char pad43c[0x440 - 0x43c];
    int m_TiredLevel;       /* 0x440 */
    int move;               /* 0x444 */
    int unk448;             /* 0x448 */
    int unk44c;             /* 0x44c */
    int unk450;             /* 0x450 */
    int unk454;             /* 0x454 */
    int unk458;             /* 0x458 */
    int m_MovableFrame;     /* 0x45c */
    char pad460[0x484 - 0x460];
    int timing;             /* 0x484 steps the ball is hit too early or too late */
    char pad488[0x494 - 0x488];
    float aimSide;          /* 0x494 */
    float aimLength;        /* 0x498 */
    char pad49c[0x4a0 - 0x49c];
    Vec4 target;            /* 0x4a0 */
    Vec4 push;              /* 0x4b0 what the aim adds to the target */
    char pad4c0[4];
    float earliest;         /* 0x4c4 where a ball hit as early as possible goes */
    float latest;           /* 0x4c8 */
    bool missed;            /* 0x4cc */
    bool missedSpecial;     /* 0x4cd */
    char pad4ce;
    unsigned char front;    /* 0x4cf forehand */
    char pad4d0[0x4d8 - 0x4d0];
    unsigned char smash;    /* 0x4d8 */
    char pad4d9[0x4e0 - 0x4d9];
    unsigned char running;  /* 0x4e0 */
    char pad4e1[3];
    int m_ShotButtonType;   /* 0x4e4 */
    int m_ShotAutoType;     /* 0x4e8 */
    char pad4ec[0x550 - 0x4ec];
    Mat4 place;             /* 0x550 the last row is the position */
    Vec4 last;              /* 0x590 */
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
    char pad5c0[0x5d0 - 0x5c0];
    Track track;            /* 0x5d0 */
    Vec4 Side() const { return side; }
};

/* The way of the ball, one point for each step. */
struct CoursePoint {
    int unk00;
    int unk04;
    enum { POINT_KIND_0, POINT_KIND_1 } unk08; /* 0x08 an enumeration, its names are not known */
    Vec4 pos;               /* 0x10 */
};

struct CourseBounce {
    int point;              /* 0x00 */
    char pad04[0x10 - 4];
    Vec4 pos;               /* 0x10 */
};

/* Array whose index is kept inside the used range. */
template <class T> struct ClampList {
    T *data;
    unsigned size;
    unsigned capacity;
    int Count() const { return size; }
    const T &at(unsigned i) const
    {
        if (!(i < size))
            i = size - 1;
        return data[i];
    }
};

struct BallCourse {
    ClampList<CoursePoint> points;      /* 0x00 */
    ClampList<CourseBounce> bounces;    /* 0x0c */
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;               /* 0x010 */
    Vec4 speed;             /* 0x020 */
    char pad030[0x110 - 0x30];
    float radius;           /* 0x110 */
    char pad114[0x1d4 - 0x114];
    int bounces;            /* 0x1d4 */
    char pad1d8[0x22c - 0x1d8];
    int state;              /* 0x22c */
    int team;               /* 0x230 */
    char pad234[0x268 - 0x234];
    int point;              /* 0x268 */
    BallCourse course;      /* 0x26c */
    Vec4 Pos() const { return pos; }
    Vec4 Speed() const { return speed; }
};

struct PlayerRecord {
    char pad00[0x34];
    int specials;           /* 0x34 */
    char pad38[0x5c - 0x38];
};

struct MatchRecord {
    char pad00[0x6c];
    PlayerRecord players[PLAYER_COUNT]; /* 0x6c */
};

struct Game {
    char pad00[0x3c];
    int state;              /* 0x3c */
    char pad40[0x70 - 0x40];
    Player *players[PLAYER_COUNT];  /* 0x70 */
    char pad80[0x88 - 0x80];
    Ball *ball;             /* 0x88 */
    char pad8c[0xa0 - 0x8c];
    MatchRecord *record;    /* 0xa0 */
    char pada4[0xa8 - 0xa4];
    void *sounds;           /* 0xa8 */
    Ball *GetBall() const { return ball; }
    bool InScene() const { return state == STATE_SCENE; }
};

struct Rule {
    char pad00[0x45];
    bool single;            /* 0x45 */
    char pad46[0x58 - 0x46];
    int serveSide;          /* 0x58 */
    bool unk5c;             /* 0x5c */
    bool unk5d;             /* 0x5d */
    bool unk5e;             /* 0x5e */
    bool unk5f;             /* 0x5f */
    char pad60[0x84 - 0x60];
    bool unk84;             /* 0x84 */
    char pad85[0x90 - 0x85];
    int phase;              /* 0x90 */
    char pad94[0x9c - 0x94];
    int lastTeam;           /* 0x9c */
    bool IsDouble() const { return !single; }
    bool Unk5d() const { return unk5d; }
    bool Unk5e() const { return unk5e; }
};

struct Judge {
    char pad000[0x3c0];
    Vec4 pos;               /* 0x3c0 */
    Vec4 Pos() const { return pos; }
};

/* Places of the people around the court. */
struct People {
    Vec4 *data;
    unsigned count;
    unsigned Count() const { return count; }
};

struct Mark {
    char pad00[0xc];
    float time;             /* 0x0c */
};

struct PlayerSlot {
    char pad00[0x7f];
    unsigned char team;     /* 0x7f */
    char pad80[0x120 - 0x80];
};

extern "C" {
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
extern const char DAT_0037a8b8[];       /* "false" */
extern const char DAT_0037abcc[];       /* "m_ShotButtonType != SHOT_BUTTON_TYPE_NUM" */
extern const char DAT_0037abf8[];       /* "m_ShotAutoType != SHOT_AUTO_TYPE_NUM" */
extern const char DAT_0037ac20[];       /* "animNoA != SHRT_MAX" */
extern const char DAT_0037ac34[];       /* "animNoB != SHRT_MAX" */
extern const char DAT_0037ac48[];       /* "m_MovableFrame >= 0.0f" */
extern const char DAT_0037ab4c[];       /* "animNoA >= 0" */
extern const char DAT_0037ac7c[];       /* "dir.x != 0.0f || dir.z != 0.0f" */
void FUN_00097e3c(const char *, ...);
extern bool DAT_003e19f8;               /* the match is played over the network */
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern Judge *DAT_003e95e0;
extern Mark DAT_003e1aa0;
extern int DAT_003f3aac;
extern PlayerSlot DAT_003eaaf0[];
extern Mat4 DAT_002cc260;               /* identity */
extern int DAT_0037a6c4;                /* steps from the button to the hit */
extern const float DAT_0037a6c8;
extern int DAT_003ea5c4;                /* steps a ball may be hit too early */
extern int DAT_003ea5c8;                /* and too late, negative */
extern int DAT_003ea6ac;                /* tries to keep the ball in the court */
extern int DAT_003ea854;                /* the ball may go out */
extern const float DAT_0037abac;
extern const float DAT_0037abb0;
extern const float DAT_0037abb4;
extern const float DAT_0037abb8;
extern const float DAT_0037abbc;
extern const float DAT_0037abc0;
extern const float DAT_0037abc4;
extern const float DAT_0037abc8;
extern const char DAT_0037ac60[];       /* "60f\n" */
extern const char DAT_0037ac68[];       /* "adjust timing! %d\n" */
extern float DAT_003ea588;
extern float DAT_003ea58c;
extern float DAT_003ea590;
extern float DAT_003ea654;              /* steps until a run counts in full */
extern float DAT_003ea67c;
extern float DAT_003ea680;
extern float DAT_003ea684;
extern float DAT_003ea68c;
extern float DAT_003ea690;
bool FUN_000b65a8(Player *);
bool FUN_000b6770(Player *);
bool FUN_000a6868(Player *, bool);
int FUN_000dfc74(Rule *, int);
bool FUN_0025e0c0(int, int, int);
bool FUN_000a9da8(Player *, const Vec4 *, const Vec4 *, int);
float FUN_000a9cb0(Player *, const Vec4 *, const Vec4 *, int);
bool FUN_000a9f70(Player *, Ball *);
bool FUN_000ac7f4(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
unsigned char FUN_000aba20(Player *, const Vec4 *, const Vec4 *, unsigned char);
unsigned char FUN_000ac150(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
unsigned char FUN_000abd80(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000a9f58(Player *, int);
unsigned char FUN_000ac53c(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
bool FUN_000ad1f4(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int);
Vec4 FUN_000aaba8(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000aaffc(Player *, const Vec4 *);
int FUN_000ab7dc(Player *, const Vec4 *);
int FUN_000ab204(Player *, const Vec4 *);
int FUN_000ac984(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int);
unsigned char FUN_000ad4d8(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int, unsigned char *);
unsigned char FUN_000ade4c(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000ab7d4(Player *, const Vec4 *, const Vec4 *, unsigned char);
unsigned char FUN_000ab68c(Player *, const Vec4 *, const Vec4 *, unsigned char);
float FUN_000ad468(Player *);
bool FUN_000ae098(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int, int);
StatRec *FUN_000b6e80(Player *);
float FUN_00170a30(StatRec *, int, StatMod *);
int FUN_000b43f0(Player *, int *, int *);
int FUN_000b44f8(Player *, int, int);
float FUN_000b0d78(Player *, int, int, unsigned char, unsigned char, int);
void FUN_000b07f0(Player *, float *, float *, const StepInput *);
Vec4 FUN_000aea60(Player *, const StepInput *, const Vec4 *, float *, float *);
Vec4 FUN_000aeb0c(Player *, const Vec4 &, const Vec4 &, float, float, int, int, int, unsigned char, unsigned char, int, bool,
                  bool, bool);
int FUN_000b0974(Player *, const Vec4 *, int, int);
void FUN_000b1558(Player *, const Vec4 *, const Vec4 *, int, int, int, const StepInput *, bool);
int FUN_000e1f50(Rule *, const Vec4 *, bool);
void FUN_000b4e20(Player *, bool, int);
void FUN_000b520c(Player *, int);
void FUN_000b53d0(Player *, int, bool, float, int, bool, float, bool, int, int, float);
Mat4 FUN_000a57c0(Player *, unsigned char, float);
void FUN_0004d64c(Mat4 *, const Mat4 *, float);
void FUN_00055c0c(Track *, float);
bool FUN_00095a24(Model *, int);
void FUN_00095448(Model *, float);
void FUN_00095578(Model *);
const Vec4 *FUN_0009575c(Model *);
People *FUN_0013f4e4(Judge *);
Player *FUN_00089f84(Game *);
void FUN_001c32b8(void *, int);
void FUN_00097e3c(const char *, ...);
unsigned FUN_0001342c();
float FUN_0000bf4c(float);              /* sinf */
float FUN_0000bc4c(float);              /* cosf */
float FUN_00022e6c(float);              /* square root */
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
float fabsf(float);
float sqrtf(float);
}

inline Vec4 Vec4::operator*(const Vec4 &o) const { Vec4 r; FUN_00022478(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022440(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_0002245c(&r, this, &o); return r; }
inline Vec4 &Vec4::operator+=(const Vec4 &o) { FUN_00022440(this, this, &o); return *this; }
inline Vec4 &Vec4::operator-=(const Vec4 &o) { FUN_0002245c(this, this, &o); return *this; }
inline void Vec4::Normalize() { FUN_00022540(this, this); w = 0.0f; }
inline Vec4 Vec4::Normalized() const { Vec4 r; FUN_00022540(&r, this); r.w = 0.0f; return r; }

/* Makes the first and the third row fit the second one, the way up. */
inline void Mat4::StraightenUp(const Vec4 &pos)
{
    FUN_00022540(&r1, &r1);
    r1.w = 0.0f;
    FUN_00022520(&r0, &r1, &r2);
    FUN_00022540(&r0, &r0);
    r0.w = 0.0f;
    FUN_00022520(&r2, &r0, &r1);
    r3 = pos;
}

inline float Percent(const float &v) { return CENTI * v; }
inline float Lerp(const float &a, const float &b, const float &t) { return a + t * (b - a); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }

/* How far the body turns for a ball that is met too early or too late. */
static inline float SwingAngle(const Player *self, float timing, unsigned char front)
{
    float angle = ANGLE_50 *
                  (timing < (float)DAT_003ea5c8 ? (float)DAT_003ea5c8
                                                : (timing > (float)DAT_003ea5c4 ? (float)DAT_003ea5c4 : timing)) /
                  (float)DAT_003ea5c4;
    if (front == (self->hand == 0))
        angle *= -1.0f;
    return angle;
}

inline float AtLeast(const float &v, const float &lo) { return v < lo ? lo : v; }
inline float AtMost(float v, float hi) { return v > hi ? hi : v; }
inline float FlatSquare(const Vec4 &v) { return v.x * v.x + v.z * v.z; }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_00022500(&a, &b); }
inline float RandomUnit() { return RANDOM_UNIT * (float)(int)(FUN_0001342c() & RANDOM_MASK); }
inline float RandomBetween(float lo, float hi) { return lo + RANDOM_UNIT * (hi - lo) * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

/* True while the ball is played and the point is open. */
static inline bool IsInPlay() { return !DAT_003e19f0->InScene() ? true : false; }
static inline bool IsBallFlying()
{
    return IsInPlay() && DAT_003e19f0->ball->state == BALL_FLYING ? true : false;
}
static inline bool IsPointOpen() { return IsBallFlying() && DAT_003e1e84->lastTeam < 0 ? true : false; }
static inline bool IsPointOpen5d() { return IsPointOpen() && !DAT_003e1e84->Unk5d() ? true : false; }
static inline bool IsRallyLive() { return IsPointOpen5d() && !DAT_003e1e84->Unk5e() ? true : false; }

static inline bool HasSkill(Player *self, int skill)
{
    if (FUN_000dfc74(DAT_003e1e84, 17) || FUN_000dfc74(DAT_003e1e84, 18) || FUN_000dfc74(DAT_003e1e84, 19))
        return true;
    return FUN_0025e0c0(DAT_003f3aac, skill, DAT_003eaaf0[self->slot].team);
}

/* True when neither the rule nor rule 3, which leaves only one button, is on. */
static inline bool IsButtonFree(int rule) { return !(FUN_000dfc74(DAT_003e1e84, rule) || FUN_000dfc74(DAT_003e1e84, 3)); }

static inline bool IsRunning(int move)
{
    if (move != 0 && move != 1)
        return true;
    return false;
}

static inline bool IsInTime(int timing) { return timing <= DAT_003ea5c4 && timing >= DAT_003ea5c8; }

static inline const Mark *ActiveMark() { return DAT_003e1aa0.time > 0.0f ? &DAT_003e1aa0 : 0; }

static inline Vec4 Along(const Vec4 &way, float distance) { return way * distance; }

/* What a speed moves in one step. */
static inline Vec4 PerStep(const Vec4 &speed) { return speed * STEP_TIME; }

static inline float Scaled(float value, const float &percent) { return CENTI * percent * value; }

/* Where something slides to in one step. */
static inline Vec4 Slide(Vec4 pos, Vec4 last)
{
    Vec4 way = (pos - last) * 0.93f;
    way.y = 0.0f;
    pos += way;
    pos.w = 1.0f;
    return pos;
}

/* True when the ball comes to the player and may still be hit. */
static inline bool CanHit(Player *self)
{
    const Ball *ball = DAT_003e19f0->ball;
    const BallCourse &course = ball->course;
    if ((self->team ^ 1) == ball->team && ball->point < course.points.Count() && self->side.z * ball->pos.z < 0.0f &&
        (!DAT_003e1e84->unk5c || (!DAT_003e19f8 && (DAT_003e1e84->unk84 || DAT_003e1e84->unk5e || DAT_003e1e84->unk5f))))
        return true;
    return false;
}

extern "C" void FUN_000a69f0(Player *self, StepInput *input)
{
    if (FUN_000b65a8(self))
        return;
    Ball *ball = DAT_003e19f0->GetBall();
    const BallCourse &course = ball->course;

    if (!self->swingWanted && !self->swinging && !FUN_000b6770(self)) {
        int motion = self->model->Motion();
        if ((self->move == 0 || self->move == 1) && IsRallyLive() && motion != 17 && motion != 18 && motion != 19 && motion != 20 && !(motion >= 55 && motion < 68)) {
            int frames = self->runFrames;
            self->runFrames = (int)AtMost((float)(frames + 1), DAT_003ea654);
        } else {
            self->runFrames = 0;
        }
    }

    if (!self->swinging && FUN_000a6868(self, true)) {
        bool start = false;
        if (!self->swingWanted) {
            if (input->values.buttons.bytes[3].st1 == 0) {
                self->m_ShotButtonType = SHOT_BUTTON_TYPE_FLAT;
                start = true;
            } else if (input->values.buttons.bytes[3].st2 == 0 && IsButtonFree(1)) {
                self->m_ShotButtonType = SHOT_BUTTON_TYPE_SLICE;
                start = true;
            } else if (input->values.buttons.bytes[3].st0 == 0 && IsButtonFree(2)) {
                start = true;
                self->m_ShotButtonType = SHOT_BUTTON_TYPE_LOB;
            }
        } else {
            start = true;
        }
        int point = ball->point + DAT_0037a6c4;
        if (start && (self->team ^ 1) == ball->team && point < course.points.Count() && !DAT_003e1e84->unk5c) {
            Vec4 at = course.points.at(point).pos * self->side;
            if (at.z >= 0.0f && FUN_000a9da8(self, &at, &self->place.r3, self->m_ShotButtonType)) {
                start = false;
                self->swingWanted = true;
            }
        }
        if (start) {
            int animNoA;
            int animNoB;
            self->front = 1;
            self->smash = 0;
            self->running = self->runFrames > 0;
            unsigned char kind9 = 0;
            unsigned char overhead = 0;
            unsigned char kind3 = 0;
            unsigned char kind4 = 0;
            unsigned char kind5 = 0;
            unsigned char smash = 0;
            unsigned char kind8 = 0;
            unsigned char kind10 = 0;
            unsigned char special = 0;
            unsigned char specialLate = 0;
            unsigned char specialEarly = 0;
            unsigned char specialHigh = 0;
            unsigned char low = 0;
            unsigned char beforeBounce = 0;
            int timing = 0;
            float rate = 1.0f;
            int bounces = 0;
            if (course.bounces.Count() > 0 && point >= course.bounces.at(0).point)
                bounces++;
            if (course.bounces.Count() > 1 && point >= course.bounces.at(1).point)
                bounces++;
            Vec4 place = self->place.r3;
            if (IsRunning(self->move)) {
                Vec4 last = self->last;
                for (int i = 0; i < DAT_0037a6c4; i++) {
                    Vec4 before = last;
                    last = place;
                    place = Slide(place, before);
                }
            }
            Vec4 ballAt = ball->Pos() * self->side;
            if ((self->team ^ 1) == ball->team && point < course.points.Count() &&
                self->side.z * course.points.at(point).pos.z < 0.0f) {
                CoursePoint hit = course.points.at(point);
                Vec4 hitAt = hit.pos;
                ballAt = hitAt * self->side;
                self->front = FUN_000a9f70(self, ball);
                timing = (int)FUN_000a9cb0(self, &ballAt, &place, self->m_ShotButtonType);
                if (!(DAT_003ea5c4 < timing) && !(timing < DAT_003ea5c8) && ActiveMark())
                    overhead = FUN_000ac7f4(self, &ballAt, &place, self->front, 1);
                if (!overhead) {
                    if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_FLAT) {
                        if (HasSkill(self, SKILL_1))
                            smash = FUN_000aba20(self, &ballAt, &place, self->front);
                        if (HasSkill(self, SKILL_3))
                            kind4 = FUN_000ac150(self, &ballAt, &place, self->front, bounces);
                        if (HasSkill(self, SKILL_1))
                            kind3 = FUN_000abd80(self, &ballAt, &place, self->front);
                        if (kind4 || kind3)
                            smash = 1;
                        if (HasSkill(self, SKILL_11) && FUN_000a9f58(self, timing))
                            kind5 = FUN_000ac53c(self, &ballAt, &place, self->front, bounces);
                    }
                    special = FUN_000ad1f4(self, &ballAt, &place, self->front, 0, 0);
                    if (special && !FUN_000ad1f4(self, &ballAt, &place, self->front, 1, 0) &&
                        (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE || self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB))
                        rate = 1.3f;
                    Vec4 reach = FUN_000aaba8(self, &ballAt, &place, self->front);
                    if ((FUN_000aaffc(self, &reach) || FUN_000ab7dc(self, &reach)) && FUN_000ab204(self, &reach) &&
                        (IsRunning(self->move) || self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE) && (timing > DAT_003ea5c4 || timing < DAT_003ea5c8) &&
                        FUN_000a9da8(self, &ballAt, &place, self->m_ShotButtonType)) {
                        special = 1;
                        if (timing > 0)
                            specialLate = 1;
                        else
                            specialEarly = 1;
                    }
                    if (FUN_000ac984(self, &ballAt, &place, self->front, 0, 1) && timing <= DAT_003ea5c4 && timing >= DAT_003ea5c8) {
                        special = 1;
                        specialHigh = 1;
                    }
                    kind8 = FUN_000ad4d8(self, &ballAt, &place, self->front, bounces, 1, &kind9);
                    if (kind9)
                        kind8 = 0;
                    kind10 = FUN_000ade4c(self, &ballAt, &place, self->front);
                    FUN_000ab7d4(self, &ballAt, &place, self->front);
                    low = FUN_000ab68c(self, &ballAt, &place, self->front);
                }
            }

            animNoA = SHRT_MAX;
            animNoB = SHRT_MAX;
            self->m_MovableFrame = -1;
            if (overhead && self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE) {
                kind10 = 1;
                overhead = 0;
            }
            if (overhead && self->m_ShotButtonType == SHOT_BUTTON_TYPE_FLAT) {
                self->front = 1;
                self->m_ShotAutoType = SHOT_SMASH;
                animNoA = 82;
                animNoB = 83;
                self->m_MovableFrame = FUN_000b6e80(self)->movable1DC;
            } else if (special) {
                self->m_ShotAutoType = SHOT_SPECIAL;
                self->running = 0;
                self->runFrames = 0;
                smash = 0;
                if (IsRallyLive())
                    self->effort += FRAME_RATE * DAT_003ea68c / FRAME_RATE;
                DAT_003e19f0->record->players[self->slot].specials++;
                if (specialLate) {
                    animNoA = 122;
                    animNoB = 123;
                } else if (specialEarly) {
                    animNoA = 124;
                    animNoB = 125;
                } else if (specialHigh) {
                    if (self->front) {
                        animNoA = 126;
                        animNoB = 127;
                    } else {
                        animNoA = 128;
                        animNoB = 129;
                    }
                } else if (self->front) {
                    animNoA = 118;
                    animNoB = 119;
                } else {
                    animNoA = 120;
                    animNoB = 121;
                }
                if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE)
                    self->m_MovableFrame = FUN_000b6e80(self)->movableMinC0;
                else if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB)
                    self->m_MovableFrame = (FUN_000b6e80(self)->movableMinC0 + FUN_000b6e80(self)->movableMaxC2) / 2;
                else
                    self->m_MovableFrame = FUN_000b6e80(self)->movableMaxC2;
            } else if (kind4) {
                self->m_ShotAutoType = SHOT_KIND_4;
                if (self->front) {
                    animNoA = 68;
                    animNoB = 84;
                } else {
                    animNoA = 69;
                    animNoB = 85;
                }
                self->m_MovableFrame = FUN_000b6e80(self)->movable1B0;
            } else if (kind8) {
                if (ballAt.y > FUN_000ad468(self)) {
                    if (self->front) {
                        animNoA = self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE ? 116 : 104;
                        animNoB = 105;
                    } else {
                        animNoA = self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE ? 117 : 106;
                        animNoB = 107;
                    }
                } else if (self->front) {
                    animNoA = 112;
                    animNoB = 113;
                } else {
                    animNoA = 114;
                    animNoB = 115;
                }
                switch (self->m_ShotButtonType) {
                default:
                    ASSERT(false, DAT_0037a8b8, 7627)
                case SHOT_BUTTON_TYPE_FLAT:
                    self->m_ShotAutoType = SHOT_KIND_8;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable118;
                    break;
                case SHOT_BUTTON_TYPE_SLICE:
                    self->m_ShotAutoType = SHOT_KIND_8;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable12C;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    self->m_ShotAutoType = SHOT_STROKE;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable100;
                    break;
                }
            } else if (kind9) {
                if (self->front) {
                    animNoA = 108;
                    animNoB = 109;
                } else {
                    animNoA = 110;
                    animNoB = 111;
                }
                switch (self->m_ShotButtonType) {
                default:
                    ASSERT(false, DAT_0037a8b8, 7659)
                case SHOT_BUTTON_TYPE_FLAT:
                    self->m_ShotAutoType = SHOT_KIND_9;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable148;
                    break;
                case SHOT_BUTTON_TYPE_SLICE:
                    self->m_ShotAutoType = SHOT_KIND_9;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable15C;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    self->m_ShotAutoType = SHOT_STROKE;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable100;
                    break;
                }
            } else if (kind10) {
                self->m_ShotAutoType = SHOT_KIND_10;
                if (self->front) {
                    animNoA = 112;
                    animNoB = 113;
                } else {
                    animNoA = 114;
                    animNoB = 115;
                }
                self->m_MovableFrame = FUN_000b6e80(self)->movable170;
            } else if (kind3) {
                self->m_ShotAutoType = SHOT_KIND_3;
                if (self->front) {
                    animNoA = 74;
                    animNoB = 94;
                } else {
                    animNoA = 75;
                    animNoB = 95;
                }
                self->m_MovableFrame = FUN_000b6e80(self)->movable188;
                beforeBounce = bounces == 0;
            } else {
                self->m_ShotAutoType = SHOT_STROKE;
                switch (self->m_ShotButtonType) {
                default:
                    ASSERT(false, DAT_0037a8b8, 7713)
                case SHOT_BUTTON_TYPE_FLAT:
                    if (low) {
                        if (self->front) {
                            animNoA = 70;
                            animNoB = 98;
                        } else {
                            animNoA = 71;
                            animNoB = 99;
                        }
                    } else if (self->front) {
                        animNoA = 70;
                        animNoB = 86;
                    } else {
                        animNoA = 71;
                        animNoB = 87;
                    }
                    if (kind5) {
                        self->m_ShotAutoType = SHOT_KIND_5;
                        self->m_MovableFrame = FUN_000b6e80(self)->movable1C8;
                    } else {
                        self->m_MovableFrame = FUN_000b6e80(self)->movableE0;
                    }
                    beforeBounce = bounces == 0;
                    if (smash) {
                        if (low) {
                            if (self->front)
                                animNoB = 100;
                            else
                                animNoB = 101;
                        } else if (self->front) {
                            animNoB = 96;
                        } else {
                            animNoB = 97;
                        }
                    }
                    break;
                case SHOT_BUTTON_TYPE_SLICE:
                    if (low) {
                        if (self->front) {
                            animNoA = 76;
                            animNoB = 102;
                        } else {
                            animNoA = 77;
                            animNoB = 103;
                        }
                    } else if (self->front) {
                        animNoA = 76;
                        animNoB = 90;
                    } else {
                        animNoA = 77;
                        animNoB = 91;
                    }
                    self->m_MovableFrame = FUN_000b6e80(self)->movableF0;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    if (overhead) {
                        animNoA = 82;
                        animNoB = 83;
                        self->m_MovableFrame = FUN_000b6e80(self)->movable1DC;
                    } else {
                        if (low) {
                            if (self->front) {
                                animNoA = 80;
                                animNoB = 98;
                            } else {
                                animNoA = 81;
                                animNoB = 99;
                            }
                        } else if (self->front) {
                            animNoA = 80;
                            animNoB = 92;
                        } else {
                            animNoA = 81;
                            animNoB = 93;
                        }
                        self->m_MovableFrame = FUN_000b6e80(self)->movable100;
                    }
                    break;
                }
            }
            self->smash = smash;
            if (beforeBounce && (self->team ^ 1) == ball->team)
                FUN_000b43f0(self, &animNoA, &animNoB);
            ASSERT(self->m_ShotButtonType != SHOT_BUTTON_TYPE_NUM, DAT_0037abcc, 7858)
            ASSERT(self->m_ShotAutoType != SHOT_AUTO_TYPE_NUM, DAT_0037abf8, 7859)
            ASSERT(animNoA != SHRT_MAX, DAT_0037ac20, 7861)
            ASSERT(animNoB != SHRT_MAX, DAT_0037ac34, 7862)
            ASSERT(self->m_MovableFrame >= 0.0f, DAT_0037ac48, 7863)

            self->place.r0 = DAT_002cc260.r0;
            self->place.r1 = DAT_002cc260.r1;
            self->place.r2 = DAT_002cc260.r2;
            if (self->m_ShotAutoType == SHOT_SPECIAL && !specialHigh) {
                if (specialLate || specialEarly) {
                    self->place.r2 = ballAt - place;
                    self->place.StraightenUp(self->place.r3);
                } else {
                    if (self->front == (self->hand == 0)) {
                        self->place.r0 = -DAT_002cc260.Row2();
                        self->place.r2 = DAT_002cc260.Row0();
                    } else {
                        self->place.r0 = DAT_002cc260.Row2();
                        self->place.r2 = -DAT_002cc260.Row0();
                    }
                    float angle = SwingAngle(self, (float)timing, self->front);
                    FUN_0004d64c(&self->place, &self->place, angle);
                }
            } else {
                self->place = FUN_000a57c0(self, self->front, (float)timing);
            }
            float at = (float)(3 - DAT_0037a6c4);
            FUN_000b53d0(self, animNoA, false, at, animNoB, false, at, true, 0, 0, 0.0f);
            if (self->m_ShotAutoType == SHOT_SPECIAL)
                FUN_00055c0c(&self->track, rate);
            self->swingWanted = 0;
            self->swinging = 1;
            self->framesToHit = DAT_0037a6c4 + 1;
        }
    }

    if (self->swinging) {
        if (self->framesToHit == 0)
            self->runFrames = 0;
        if (self->framesToHit > 0 && --self->framesToHit == 0) {
            int hit = false;
            if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE &&
                (self->m_ShotAutoType == SHOT_STROKE || self->m_ShotAutoType == SHOT_KIND_8 || self->m_ShotAutoType == SHOT_KIND_9)) {
                float aimSide, aimLength;
                FUN_000b07f0(self, &aimSide, &aimLength, input);
                if (aimLength < 0.0f) {
                    if (self->m_ShotAutoType != SHOT_STROKE) {
                        int animNoA = self->front ? 78 : 79;
                        ASSERT(animNoA >= 0, DAT_0037ab4c, 7978)
                        FUN_000b53d0(self, animNoA, false, self->model->Frame(), SHRT_MAX, false, 0.0f, true, 0,
                                     0, 0.0f);
                    }
                    self->m_ShotAutoType = SHOT_KIND_6;
                    self->m_MovableFrame = FUN_000b6e80(self)->movable198;
                }
            }
            self->timing = 0;
            if (CanHit(self)) {
                bool miss = true;
                Vec4 from = ball->pos;
                Vec4 ballAt = from * self->side;
                bool near = false;
                bool can = FUN_000a9da8(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                if (!can) {
                    from -= PerStep(ball->Speed()) * 0.5f;
                    ballAt = from * self->side;
                    can = FUN_000a9da8(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                    if (can)
                        FUN_00097e3c(DAT_0037ac60);
                }
                self->timing = (int)FUN_000a9cb0(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                if (can) {
                    bool hits = FUN_000ae098(self, &ballAt, &self->place.r3, self->front, ball->bounces, self->m_ShotButtonType,
                                             self->m_ShotAutoType);
                    if (!hits && FUN_000ad1f4(self, &ballAt, &self->place.r3, self->front, 0, 1) &&
                        self->m_ShotAutoType == SHOT_SPECIAL &&
                        (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE || self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB)) {
                        Vec4 reach = FUN_000aaba8(self, &ballAt, &self->place.r3, self->front);
                        float over = (reach.x - CENTI * FUN_00170a30(FUN_000b6e80(self), self->m_TiredLevel, self->mod)) / 0.5f;
                        if (!self->front)
                            over *= 1.5f;
                        over = Clamp(over, DAT_0037abac, DAT_0037abb0);
                        float chance = self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE ? 1.0f : 0.5f;
                        chance += over * (DAT_0037abb4 - chance);
                        if (RandomUnit() < chance)
                            hits = true;
                    }
                    if (hits) {
                        bool fails = false;
                        self->aimSide = 0.0f;
                        self->aimLength = 0.0f;
                        self->target = FUN_000aea60(self, input, &from, &self->aimSide, &self->aimLength);
                        self->earliest = FUN_000aeb0c(self, from, self->target, self->aimSide, self->aimLength, self->m_ShotButtonType,
                                                      self->m_ShotAutoType, DAT_003ea5c4, self->front, self->smash, self->move, false,
                                                      false, false).x;
                        self->latest = FUN_000aeb0c(self, from, self->target, self->aimSide, self->aimLength, self->m_ShotButtonType,
                                                    self->m_ShotAutoType, DAT_003ea5c8, self->front, self->smash, self->move, false, false,
                                                    false).x;
                        int wild = SHOT_AUTO_TYPE_NUM;
                        float shorter = 0.0f;
                        Vec4 target = self->target;
                        Vec4 to;
                        if (self->m_ShotAutoType == SHOT_KIND_6) {
                            float power = FUN_000b0d78(self, self->m_ShotButtonType, self->m_ShotAutoType, self->smash, self->front, self->move);
                            shorter = Lerp(Percent(DAT_003ea58c), Percent(DAT_003ea588), power / 150.0f);
                            shorter += Scaled((float)FUN_000b44f8(self, self->m_ShotButtonType, self->m_ShotAutoType), DAT_003ea590);
                            shorter *= -1.0f;
                            target.z += shorter * self->side.z;
                        }
                        if (!DAT_003ea854 && !self->smash && self->m_ShotAutoType != SHOT_SMASH) {
                            int tries = DAT_003ea6ac;
                            for (int i = 0; i < tries; i++) {
                                to = target;
                                to += FUN_000aeb0c(self, from, to, self->aimSide, self->aimLength, self->m_ShotButtonType, self->m_ShotAutoType,
                                                   self->timing, self->front, self->smash, self->move, false, false, false);
                                Vec4 spot = to * self->side;
                                if (FUN_000e1f50(DAT_003e1e84, &spot, false))
                                    break;
                                Vec4 atNet = spot;
                                atNet.z = 1.0f;
                                if (FUN_000e1f50(DAT_003e1e84, &atNet, false))
                                    break;
                                int step = spot.x > 0.0f ? 1 : -1;
                                if (self->front != (self->hand == 0))
                                    step = -step;
                                self->timing += step;
                                FUN_00097e3c(DAT_0037ac68, i + 1);
                            }
                        }
                        if (self->m_ShotAutoType != SHOT_SPECIAL && (self->timing > DAT_003ea5c4 || self->timing < DAT_003ea5c8) && RandomUnit() < 0.25f) {
                            fails = true;
                            self->m_ShotAutoType = SHOT_SPECIAL;
                            self->smash = 0;
                            self->running = 0;
                            self->runFrames = 0;
                        }
                        to = target;
                        if (self->m_ShotAutoType == SHOT_SPECIAL)
                            wild = FUN_000b0974(self, &from, self->m_ShotButtonType, self->timing);
                        Vec4 more = FUN_000aeb0c(self, from, to, self->aimSide, self->aimLength, self->m_ShotButtonType, self->m_ShotAutoType,
                                                 self->timing, self->front, self->smash, self->move, true, true,
                                                 wild != SHOT_AUTO_TYPE_NUM);
                        self->push.y += shorter;
                        to += more;
                        if (self->m_ShotAutoType != SHOT_SPECIAL && (self->timing > DAT_003ea5c4 || self->timing < DAT_003ea5c8)) {
                            self->m_ShotAutoType = SHOT_NET;
                            self->smash = 0;
                            self->running = 0;
                            self->runFrames = 0;
                            to = self->target;
                            float low = -30.0f;
                            float high = -low;
                            float turn = 60.0f * (float)-(self->timing < 0 ? -1 : 1);
                            if (self->front != (self->hand == 0))
                                turn = -turn;
                            if (turn < 0.0f)
                                low += turn;
                            else
                                high += turn;
                            float angle = RADIAN * RandomBetween(low, high);
                            float length = FlatLength(to - from);
                            int above = from.y - 0.5f * -Percent(FUN_000b6e80(self)->standReach) < 0.0f ? -1 : 1;
                            length = Clamp(length + 0.5f * (COURT_LENGTH * -(float)above), DAT_0037abb8, DAT_0037abbc);
                            to = from;
                            to.x += self->side.x * (length * FUN_0000bf4c(angle));
                            to.z += self->side.z * (length * FUN_0000bc4c(angle));
                            to.y = -DAT_003e19f0->ball->radius;
                            Vec4 way = (to - from).Normalized();
                            Vec4 targets[2];
                            int count = 0;
                            if (DAT_003e1e84->IsDouble()) {
                                targets[count++] = *FUN_0009575c(DAT_003e19f0->players[(self->slot + 2) % PLAYER_COUNT]->model) + Vec4(0.0f, 1.0f - 1.8f, 0.0f, 0.0f);
                            }
                            targets[count++] = DAT_003e95e0->Pos() + Vec4(0.0f, 1.2f - 1.6f, 0.0f, 0.0f);
                            People *people = FUN_0013f4e4(DAT_003e95e0);
                            int others = people->Count();
                            int all = count + others;
                            for (int i = 0; i < all; i++) {
                                Vec4 body = i < count ? targets[i] : people->data[i - count];
                                Vec4 toBody = (body - from).Normalized();
                                if (Dot(way, toBody) > FUN_0000bc4c(ANGLE_15) && RandomUnit() < 0.5f) {
                                    float distance = Length(body - from);
                                    distance = Clamp(distance + (RandomUnit() - 0.5f), DAT_0037abc0, DAT_0037abc4);
                                    to = from + Along(toBody, distance);
                                    to.w = 1.0f;
                                    break;
                                }
                            }
                        }
                        if (self == FUN_00089f84(DAT_003e19f0) && ball->bounces == 0 && course.bounces.Count() > 0) {
                            Vec4 bounce = course.bounces.at(0).pos;
                            if (FlatSquare(bounce - ball->Pos()) < 4.0f) {
                                Vec4 spot = bounce * DAT_003e19f0->players[self->slot ^ 1]->Side();
                                bool serve = DAT_003e1e84->phase == 1;
                                float middle = 0.0f;
                                if (serve)
                                    middle = 0.5f * (HALF_WIDTH * (float)-DAT_003e1e84->serveSide);
                                int away = spot.x - middle < 0.0f ? -1 : 1;
                                float inside = DAT_0037a6c8;
                                spot.x -= inside * (float)away;
                                if (spot.z > SERVICE_LENGTH)
                                    spot.z -= inside;
                                if (!FUN_000e1f50(DAT_003e1e84, &spot, serve))
                                    FUN_001c32b8(DAT_003e19f0->sounds, SOUND_NEAR_LINE);
                            }
                        }
                        if (self->m_ShotAutoType != SHOT_NET && self->side.z * (to.z - from.z) < 1.0f) {
                            Vec4 dir = self->target;
                            dir.x += self->push.x * self->side.x;
                            dir -= from;
                            ASSERT(dir.x != 0.0f || dir.z != 0.0f, DAT_0037ac7c, 8270)
                            dir.Normalize();
                            Vec4 spot = from + dir * 1.0f;
                            to.x = spot.x;
                            to.z = spot.z;
                        }
                        bool special = wild != SHOT_AUTO_TYPE_NUM;
                        FUN_000b1558(self, &from, &to, self->m_ShotButtonType, special ? wild : self->m_ShotAutoType, self->timing, input,
                                     special);
                        if (fails)
                            self->m_ShotAutoType = SHOT_NET;
                        self->missed = false;
                        self->missedSpecial = false;
                        miss = false;
                        hit = true;
                        near = true;
                    } else {
                        near = true;
                    }
                }
                if (fabsf(ballAt.z - self->place.r3.z) <= 12.0f && fabsf(ballAt.x - self->place.r3.x) <= 5.5f && miss) {
                    self->missed = true;
                    if (self->m_ShotAutoType == SHOT_SPECIAL)
                        self->missedSpecial = true;
                    near = true;
                }
                if (near)
                    FUN_000b4e20(self, miss, 0);
                if (miss || self->m_ShotAutoType == SHOT_NET) {
                    int animNoA = MOTION_NONE;
                    int animNoB = MOTION_NONE;
                    if (self->m_ShotAutoType == SHOT_SMASH) {
                        animNoA = 134;
                        animNoB = 135;
                    } else if (self->m_ShotAutoType != SHOT_SPECIAL) {
                        if (self->front) {
                            animNoA = 130;
                            animNoB = 131;
                        } else {
                            animNoA = 132;
                            animNoB = 133;
                        }
                    }
                    if (animNoA >= 0 && animNoB >= 0)
                        FUN_000b53d0(self, animNoA, false, 0.0f, animNoB, false, 0.0f, true, 0, 0, 0.0f);
                }
            }
            if (IsRallyLive() && self->m_ShotAutoType != SHOT_SPECIAL) {
                if (self->m_ShotAutoType == SHOT_SMASH) {
                    self->effort += FRAME_RATE * DAT_003ea690 / FRAME_RATE;
                } else {
                    float rate = 1.0f;
                    if (hit) {
                        switch (self->m_ShotButtonType) {
                        case SHOT_BUTTON_TYPE_FLAT:
                            rate = Percent(DAT_003ea67c);
                            break;
                        case SHOT_BUTTON_TYPE_SLICE:
                            rate = Percent(DAT_003ea680);
                            break;
                        case SHOT_BUTTON_TYPE_LOB:
                            rate = Percent(DAT_003ea684);
                            break;
                        }
                    }
                    self->effort += FRAME_RATE * rate / FRAME_RATE * (float)self->m_MovableFrame;
                }
            }
        }
    }

    if (self->swinging && (self->model->Frame() >= (float)self->m_MovableFrame || FUN_00095a24(self->model, -1))) {
        switch (self->model->Motion()) {
        case 118:
            FUN_000b520c(self, 62);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        case 120:
            FUN_000b520c(self, 63);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        case 122:
            FUN_000b520c(self, 64);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        case 124:
            FUN_000b520c(self, 65);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        case 126:
            FUN_000b520c(self, 66);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        case 128:
            FUN_000b520c(self, 67);
            FUN_00095448(self->model, 2.0f);
            FUN_00095578(self->model);
            break;
        default:
            self->swingWanted = 0;
            self->swinging = 0;
            self->runFrames = 0;
            self->framesToHit = 0;
            self->framesLeft = (int)AtLeast(self->model->Rest(), DAT_0037abc8);
            self->running = 0;
            self->move = 0;
            self->unk448 = 0;
            self->unk44c = 0;
            self->unk450 = 0;
            self->unk454 = 0;
            self->unk458 = 0;
            break;
        }
    }
}
