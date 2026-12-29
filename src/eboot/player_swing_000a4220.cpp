/* HSTMATCH module=EBOOT.BIN start=0x000a4220 end=0x000a72e8 symbol=FUN_000a4220 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the list of people counts in unsigned, the sum of the targets takes its number from a local; exact match verified; names and types await human review. */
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
extern bool DAT_003386b8;               /* the match is played over the network */
extern Game *DAT_003386b0;
extern Rule *DAT_00338b44;
extern Judge *DAT_003402a0;
extern Mark DAT_00338760;
extern int DAT_0034a77c;
extern PlayerSlot DAT_003417b8[];
extern Mat4 DAT_002bc410;               /* identity */
extern int DAT_002d4360;                /* steps from the button to the hit */
extern const float DAT_002d4364;
extern int DAT_00341284;                /* steps a ball may be hit too early */
extern int DAT_00341288;                /* and too late, negative */
extern int DAT_0034136c;                /* tries to keep the ball in the court */
extern int DAT_00341514;                /* the ball may go out */
extern const float DAT_002d4668;
extern const float DAT_002d466c;
extern const float DAT_002d4670;
extern const float DAT_002d4674;
extern const float DAT_002d4678;
extern const float DAT_002d467c;
extern const float DAT_002d4680;
extern const float DAT_002d4684;
extern const char DAT_002d4688[];       /* "60f\n" */
extern const char DAT_002d4690[];       /* "adjust timing! %d\n" */
extern float DAT_00341248;
extern float DAT_0034124c;
extern float DAT_00341250;
extern float DAT_00341314;              /* steps until a run counts in full */
extern float DAT_0034133c;
extern float DAT_00341340;
extern float DAT_00341344;
extern float DAT_0034134c;
extern float DAT_00341350;
bool FUN_000b3390(Player *);
bool FUN_000b3558(Player *);
bool FUN_000a4098(Player *, bool);
int FUN_000dbc54(Rule *, int);
bool FUN_0024de88(int, int, int);
bool FUN_000a73e0(Player *, const Vec4 *, const Vec4 *, int);
float FUN_000a72e8(Player *, const Vec4 *, const Vec4 *, int);
bool FUN_000a75a8(Player *, Ball *);
bool FUN_000a9e00(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
unsigned char FUN_000a902c(Player *, const Vec4 *, const Vec4 *, unsigned char);
unsigned char FUN_000a975c(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
unsigned char FUN_000a938c(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000a7590(Player *, int);
unsigned char FUN_000a9b48(Player *, const Vec4 *, const Vec4 *, unsigned char, int);
bool FUN_000aa800(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int);
Vec4 FUN_000a81b4(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000a8608(Player *, const Vec4 *);
int FUN_000a8de8(Player *, const Vec4 *);
int FUN_000a8810(Player *, const Vec4 *);
int FUN_000a9f90(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int);
unsigned char FUN_000aaae4(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int, unsigned char *);
unsigned char FUN_000ab458(Player *, const Vec4 *, const Vec4 *, unsigned char);
int FUN_000a8de0(Player *, const Vec4 *, const Vec4 *, unsigned char);
unsigned char FUN_000a8c98(Player *, const Vec4 *, const Vec4 *, unsigned char);
float FUN_000aaa74(Player *);
bool FUN_000ab6a4(Player *, const Vec4 *, const Vec4 *, unsigned char, int, int, int);
StatRec *FUN_000b3c68(Player *);
float FUN_001644bc(StatRec *, int, StatMod *);
int FUN_000b1404(Player *, int *, int *);
int FUN_000b150c(Player *, int, int);
float FUN_000ae050(Player *, int, int, unsigned char, unsigned char, int);
void FUN_000adb10(Player *, float *, float *, const StepInput *);
Vec4 FUN_000ac04c(Player *, const StepInput *, const Vec4 *, float *, float *);
Vec4 FUN_000ac0f8(Player *, const Vec4 &, const Vec4 &, float, float, int, int, int, unsigned char, unsigned char, int, bool,
                  bool, bool);
int FUN_000adc94(Player *, const Vec4 *, int, int);
void FUN_000ae774(Player *, const Vec4 *, const Vec4 *, int, int, int, const StepInput *, bool);
int FUN_000ddd64(Rule *, const Vec4 *, bool);
void FUN_000b1e34(Player *, bool, int);
void FUN_000b21f4(Player *, int);
void FUN_000b237c(Player *, int, bool, float, int, bool, float, bool, int, int, float);
Mat4 FUN_000a3054(Player *, unsigned char, float);
void FUN_0004d2d4(Mat4 *, const Mat4 *, float);
void FUN_000550ec(Track *, float);
bool FUN_00093b00(Model *, int);
void FUN_00093524(Model *, float);
void FUN_00093654(Model *);
const Vec4 *FUN_00093838(Model *);
People *FUN_00133e98(Judge *);
Player *FUN_0008882c(Game *);
void FUN_001b5640(void *, int);
void FUN_00096994(const char *, ...);
unsigned FUN_0001342c();
float FUN_0000bf34(float);              /* sinf */
float FUN_0000bc34(float);              /* cosf */
float FUN_00022e44(float);              /* square root */
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
float FUN_000224d8(const Vec4 *, const Vec4 *);
void FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022518(Vec4 *, const Vec4 *);
float fabsf(float);
float sqrtf(float);
}

inline Vec4 Vec4::operator*(const Vec4 &o) const { Vec4 r; FUN_00022450(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_00022498(&r, this, s); return r; }
inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022418(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_00022434(&r, this, &o); return r; }
inline Vec4 &Vec4::operator+=(const Vec4 &o) { FUN_00022418(this, this, &o); return *this; }
inline Vec4 &Vec4::operator-=(const Vec4 &o) { FUN_00022434(this, this, &o); return *this; }
inline void Vec4::Normalize() { FUN_00022518(this, this); w = 0.0f; }
inline Vec4 Vec4::Normalized() const { Vec4 r; FUN_00022518(&r, this); r.w = 0.0f; return r; }

/* Makes the first and the third row fit the second one, the way up. */
inline void Mat4::StraightenUp(const Vec4 &pos)
{
    FUN_00022518(&r1, &r1);
    r1.w = 0.0f;
    FUN_000224f8(&r0, &r1, &r2);
    FUN_00022518(&r0, &r0);
    r0.w = 0.0f;
    FUN_000224f8(&r2, &r0, &r1);
    r3 = pos;
}

inline float Percent(const float &v) { return CENTI * v; }
inline float Lerp(const float &a, const float &b, const float &t) { return a + t * (b - a); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }

/* How far the body turns for a ball that is met too early or too late. */
static inline float SwingAngle(const Player *self, float timing, unsigned char front)
{
    float angle = ANGLE_50 *
                  (timing < (float)DAT_00341288 ? (float)DAT_00341288
                                                : (timing > (float)DAT_00341284 ? (float)DAT_00341284 : timing)) /
                  (float)DAT_00341284;
    if (front == (self->hand == 0))
        angle *= -1.0f;
    return angle;
}

inline float AtLeast(const float &v, const float &lo) { return v < lo ? lo : v; }
inline float AtMost(float v, float hi) { return v > hi ? hi : v; }
inline float FlatSquare(const Vec4 &v) { return v.x * v.x + v.z * v.z; }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_000224d8(&a, &b); }
inline float RandomUnit() { return RANDOM_UNIT * (float)(int)(FUN_0001342c() & RANDOM_MASK); }
inline float RandomBetween(float lo, float hi) { return lo + RANDOM_UNIT * (hi - lo) * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

/* True while the ball is played and the point is open. */
static inline bool IsInPlay() { return !DAT_003386b0->InScene() ? true : false; }
static inline bool IsBallFlying()
{
    return IsInPlay() && DAT_003386b0->ball->state == BALL_FLYING ? true : false;
}
static inline bool IsPointOpen() { return IsBallFlying() && DAT_00338b44->lastTeam < 0 ? true : false; }
static inline bool IsPointOpen5d() { return IsPointOpen() && !DAT_00338b44->Unk5d() ? true : false; }
static inline bool IsRallyLive() { return IsPointOpen5d() && !DAT_00338b44->Unk5e() ? true : false; }

static inline bool HasSkill(Player *self, int skill)
{
    if (FUN_000dbc54(DAT_00338b44, 17) || FUN_000dbc54(DAT_00338b44, 18) || FUN_000dbc54(DAT_00338b44, 19))
        return true;
    return FUN_0024de88(DAT_0034a77c, skill, DAT_003417b8[self->slot].team);
}

/* True when neither the rule nor rule 3, which leaves only one button, is on. */
static inline bool IsButtonFree(int rule) { return !(FUN_000dbc54(DAT_00338b44, rule) || FUN_000dbc54(DAT_00338b44, 3)); }

static inline bool IsRunning(int move)
{
    if (move != 0 && move != 1)
        return true;
    return false;
}

static inline bool IsInTime(int timing) { return timing <= DAT_00341284 && timing >= DAT_00341288; }

static inline const Mark *ActiveMark() { return DAT_00338760.time > 0.0f ? &DAT_00338760 : 0; }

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
    const Ball *ball = DAT_003386b0->ball;
    const BallCourse &course = ball->course;
    if ((self->team ^ 1) == ball->team && ball->point < course.points.Count() && self->side.z * ball->pos.z < 0.0f &&
        (!DAT_00338b44->unk5c || (!DAT_003386b8 && (DAT_00338b44->unk84 || DAT_00338b44->unk5e || DAT_00338b44->unk5f))))
        return true;
    return false;
}

extern "C" void FUN_000a4220(Player *self, StepInput *input)
{
    if (FUN_000b3390(self))
        return;
    Ball *ball = DAT_003386b0->GetBall();
    const BallCourse &course = ball->course;

    if (!self->swingWanted && !self->swinging && !FUN_000b3558(self)) {
        int motion = self->model->Motion();
        if ((self->move == 0 || self->move == 1) && IsRallyLive() && motion != 17 && motion != 18 && motion != 19 && motion != 20 && !(motion >= 55 && motion < 68)) {
            int frames = self->runFrames;
            self->runFrames = (int)AtMost((float)(frames + 1), DAT_00341314);
        } else {
            self->runFrames = 0;
        }
    }

    if (!self->swinging && FUN_000a4098(self, true)) {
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
        int point = ball->point + DAT_002d4360;
        if (start && (self->team ^ 1) == ball->team && point < course.points.Count() && !DAT_00338b44->unk5c) {
            Vec4 at = course.points.at(point).pos * self->side;
            if (at.z >= 0.0f && FUN_000a73e0(self, &at, &self->place.r3, self->m_ShotButtonType)) {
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
                for (int i = 0; i < DAT_002d4360; i++) {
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
                self->front = FUN_000a75a8(self, ball);
                timing = (int)FUN_000a72e8(self, &ballAt, &place, self->m_ShotButtonType);
                if (!(DAT_00341284 < timing) && !(timing < DAT_00341288) && ActiveMark())
                    overhead = FUN_000a9e00(self, &ballAt, &place, self->front, 1);
                if (!overhead) {
                    if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_FLAT) {
                        if (HasSkill(self, SKILL_1))
                            smash = FUN_000a902c(self, &ballAt, &place, self->front);
                        if (HasSkill(self, SKILL_3))
                            kind4 = FUN_000a975c(self, &ballAt, &place, self->front, bounces);
                        if (HasSkill(self, SKILL_1))
                            kind3 = FUN_000a938c(self, &ballAt, &place, self->front);
                        if (kind4 || kind3)
                            smash = 1;
                        if (HasSkill(self, SKILL_11) && FUN_000a7590(self, timing))
                            kind5 = FUN_000a9b48(self, &ballAt, &place, self->front, bounces);
                    }
                    special = FUN_000aa800(self, &ballAt, &place, self->front, 0, 0);
                    if (special && !FUN_000aa800(self, &ballAt, &place, self->front, 1, 0) &&
                        (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE || self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB))
                        rate = 1.3f;
                    Vec4 reach = FUN_000a81b4(self, &ballAt, &place, self->front);
                    if ((FUN_000a8608(self, &reach) || FUN_000a8de8(self, &reach)) && FUN_000a8810(self, &reach) &&
                        (IsRunning(self->move) || self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE) && (timing > DAT_00341284 || timing < DAT_00341288) &&
                        FUN_000a73e0(self, &ballAt, &place, self->m_ShotButtonType)) {
                        special = 1;
                        if (timing > 0)
                            specialLate = 1;
                        else
                            specialEarly = 1;
                    }
                    if (FUN_000a9f90(self, &ballAt, &place, self->front, 0, 1) && timing <= DAT_00341284 && timing >= DAT_00341288) {
                        special = 1;
                        specialHigh = 1;
                    }
                    kind8 = FUN_000aaae4(self, &ballAt, &place, self->front, bounces, 1, &kind9);
                    if (kind9)
                        kind8 = 0;
                    kind10 = FUN_000ab458(self, &ballAt, &place, self->front);
                    FUN_000a8de0(self, &ballAt, &place, self->front);
                    low = FUN_000a8c98(self, &ballAt, &place, self->front);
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
                self->m_MovableFrame = FUN_000b3c68(self)->movable1DC;
            } else if (special) {
                self->m_ShotAutoType = SHOT_SPECIAL;
                self->running = 0;
                self->runFrames = 0;
                smash = 0;
                if (IsRallyLive())
                    self->effort += FRAME_RATE * DAT_0034134c / FRAME_RATE;
                DAT_003386b0->record->players[self->slot].specials++;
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
                    self->m_MovableFrame = FUN_000b3c68(self)->movableMinC0;
                else if (self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB)
                    self->m_MovableFrame = (FUN_000b3c68(self)->movableMinC0 + FUN_000b3c68(self)->movableMaxC2) / 2;
                else
                    self->m_MovableFrame = FUN_000b3c68(self)->movableMaxC2;
            } else if (kind4) {
                self->m_ShotAutoType = SHOT_KIND_4;
                if (self->front) {
                    animNoA = 68;
                    animNoB = 84;
                } else {
                    animNoA = 69;
                    animNoB = 85;
                }
                self->m_MovableFrame = FUN_000b3c68(self)->movable1B0;
            } else if (kind8) {
                if (ballAt.y > FUN_000aaa74(self)) {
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
                case SHOT_BUTTON_TYPE_FLAT:
                    self->m_ShotAutoType = SHOT_KIND_8;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable118;
                    break;
                case SHOT_BUTTON_TYPE_SLICE:
                    self->m_ShotAutoType = SHOT_KIND_8;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable12C;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    self->m_ShotAutoType = SHOT_STROKE;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable100;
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
                case SHOT_BUTTON_TYPE_FLAT:
                    self->m_ShotAutoType = SHOT_KIND_9;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable148;
                    break;
                case SHOT_BUTTON_TYPE_SLICE:
                    self->m_ShotAutoType = SHOT_KIND_9;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable15C;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    self->m_ShotAutoType = SHOT_STROKE;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable100;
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
                self->m_MovableFrame = FUN_000b3c68(self)->movable170;
            } else if (kind3) {
                self->m_ShotAutoType = SHOT_KIND_3;
                if (self->front) {
                    animNoA = 74;
                    animNoB = 94;
                } else {
                    animNoA = 75;
                    animNoB = 95;
                }
                self->m_MovableFrame = FUN_000b3c68(self)->movable188;
                beforeBounce = bounces == 0;
            } else {
                self->m_ShotAutoType = SHOT_STROKE;
                switch (self->m_ShotButtonType) {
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
                        self->m_MovableFrame = FUN_000b3c68(self)->movable1C8;
                    } else {
                        self->m_MovableFrame = FUN_000b3c68(self)->movableE0;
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
                    self->m_MovableFrame = FUN_000b3c68(self)->movableF0;
                    break;
                case SHOT_BUTTON_TYPE_LOB:
                    if (overhead) {
                        animNoA = 82;
                        animNoB = 83;
                        self->m_MovableFrame = FUN_000b3c68(self)->movable1DC;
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
                        self->m_MovableFrame = FUN_000b3c68(self)->movable100;
                    }
                    break;
                }
            }
            self->smash = smash;
            if (beforeBounce && (self->team ^ 1) == ball->team)
                FUN_000b1404(self, &animNoA, &animNoB);

            self->place.r0 = DAT_002bc410.r0;
            self->place.r1 = DAT_002bc410.r1;
            self->place.r2 = DAT_002bc410.r2;
            if (self->m_ShotAutoType == SHOT_SPECIAL && !specialHigh) {
                if (specialLate || specialEarly) {
                    self->place.r2 = ballAt - place;
                    self->place.StraightenUp(self->place.r3);
                } else {
                    if (self->front == (self->hand == 0)) {
                        self->place.r0 = -DAT_002bc410.Row2();
                        self->place.r2 = DAT_002bc410.Row0();
                    } else {
                        self->place.r0 = DAT_002bc410.Row2();
                        self->place.r2 = -DAT_002bc410.Row0();
                    }
                    float angle = SwingAngle(self, (float)timing, self->front);
                    FUN_0004d2d4(&self->place, &self->place, angle);
                }
            } else {
                self->place = FUN_000a3054(self, self->front, (float)timing);
            }
            float at = (float)(3 - DAT_002d4360);
            FUN_000b237c(self, animNoA, false, at, animNoB, false, at, true, 0, 0, 0.0f);
            if (self->m_ShotAutoType == SHOT_SPECIAL)
                FUN_000550ec(&self->track, rate);
            self->swingWanted = 0;
            self->swinging = 1;
            self->framesToHit = DAT_002d4360 + 1;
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
                FUN_000adb10(self, &aimSide, &aimLength, input);
                if (aimLength < 0.0f) {
                    if (self->m_ShotAutoType != SHOT_STROKE) {
                        int animNoA = self->front ? 78 : 79;
                        FUN_000b237c(self, animNoA, false, self->model->Frame(), SHRT_MAX, false, 0.0f, true, 0,
                                     0, 0.0f);
                    }
                    self->m_ShotAutoType = SHOT_KIND_6;
                    self->m_MovableFrame = FUN_000b3c68(self)->movable198;
                }
            }
            self->timing = 0;
            if (CanHit(self)) {
                bool miss = true;
                Vec4 from = ball->pos;
                Vec4 ballAt = from * self->side;
                bool near = false;
                bool can = FUN_000a73e0(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                if (!can) {
                    from -= PerStep(ball->Speed()) * 0.5f;
                    ballAt = from * self->side;
                    can = FUN_000a73e0(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                    if (can)
                        FUN_00096994(DAT_002d4688);
                }
                self->timing = (int)FUN_000a72e8(self, &ballAt, &self->place.r3, self->m_ShotButtonType);
                if (can) {
                    bool hits = FUN_000ab6a4(self, &ballAt, &self->place.r3, self->front, ball->bounces, self->m_ShotButtonType,
                                             self->m_ShotAutoType);
                    if (!hits && FUN_000aa800(self, &ballAt, &self->place.r3, self->front, 0, 1) &&
                        self->m_ShotAutoType == SHOT_SPECIAL &&
                        (self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE || self->m_ShotButtonType == SHOT_BUTTON_TYPE_LOB)) {
                        Vec4 reach = FUN_000a81b4(self, &ballAt, &self->place.r3, self->front);
                        float over = (reach.x - CENTI * FUN_001644bc(FUN_000b3c68(self), self->m_TiredLevel, self->mod)) / 0.5f;
                        if (!self->front)
                            over *= 1.5f;
                        over = Clamp(over, DAT_002d4668, DAT_002d466c);
                        float chance = self->m_ShotButtonType == SHOT_BUTTON_TYPE_SLICE ? 1.0f : 0.5f;
                        chance += over * (DAT_002d4670 - chance);
                        if (RandomUnit() < chance)
                            hits = true;
                    }
                    if (hits) {
                        bool fails = false;
                        self->aimSide = 0.0f;
                        self->aimLength = 0.0f;
                        self->target = FUN_000ac04c(self, input, &from, &self->aimSide, &self->aimLength);
                        self->earliest = FUN_000ac0f8(self, from, self->target, self->aimSide, self->aimLength, self->m_ShotButtonType,
                                                      self->m_ShotAutoType, DAT_00341284, self->front, self->smash, self->move, false,
                                                      false, false).x;
                        self->latest = FUN_000ac0f8(self, from, self->target, self->aimSide, self->aimLength, self->m_ShotButtonType,
                                                    self->m_ShotAutoType, DAT_00341288, self->front, self->smash, self->move, false, false,
                                                    false).x;
                        int wild = SHOT_AUTO_TYPE_NUM;
                        float shorter = 0.0f;
                        Vec4 target = self->target;
                        Vec4 to;
                        if (self->m_ShotAutoType == SHOT_KIND_6) {
                            float power = FUN_000ae050(self, self->m_ShotButtonType, self->m_ShotAutoType, self->smash, self->front, self->move);
                            shorter = Lerp(Percent(DAT_0034124c), Percent(DAT_00341248), power / 150.0f);
                            shorter += Scaled((float)FUN_000b150c(self, self->m_ShotButtonType, self->m_ShotAutoType), DAT_00341250);
                            shorter *= -1.0f;
                            target.z += shorter * self->side.z;
                        }
                        if (!DAT_00341514 && !self->smash && self->m_ShotAutoType != SHOT_SMASH) {
                            int tries = DAT_0034136c;
                            for (int i = 0; i < tries; i++) {
                                to = target;
                                to += FUN_000ac0f8(self, from, to, self->aimSide, self->aimLength, self->m_ShotButtonType, self->m_ShotAutoType,
                                                   self->timing, self->front, self->smash, self->move, false, false, false);
                                Vec4 spot = to * self->side;
                                if (FUN_000ddd64(DAT_00338b44, &spot, false))
                                    break;
                                Vec4 atNet = spot;
                                atNet.z = 1.0f;
                                if (FUN_000ddd64(DAT_00338b44, &atNet, false))
                                    break;
                                int step = spot.x > 0.0f ? 1 : -1;
                                if (self->front != (self->hand == 0))
                                    step = -step;
                                self->timing += step;
                                FUN_00096994(DAT_002d4690, i + 1);
                            }
                        }
                        if (self->m_ShotAutoType != SHOT_SPECIAL && (self->timing > DAT_00341284 || self->timing < DAT_00341288) && RandomUnit() < 0.25f) {
                            fails = true;
                            self->m_ShotAutoType = SHOT_SPECIAL;
                            self->smash = 0;
                            self->running = 0;
                            self->runFrames = 0;
                        }
                        to = target;
                        if (self->m_ShotAutoType == SHOT_SPECIAL)
                            wild = FUN_000adc94(self, &from, self->m_ShotButtonType, self->timing);
                        Vec4 more = FUN_000ac0f8(self, from, to, self->aimSide, self->aimLength, self->m_ShotButtonType, self->m_ShotAutoType,
                                                 self->timing, self->front, self->smash, self->move, true, true,
                                                 wild != SHOT_AUTO_TYPE_NUM);
                        self->push.y += shorter;
                        to += more;
                        if (self->m_ShotAutoType != SHOT_SPECIAL && (self->timing > DAT_00341284 || self->timing < DAT_00341288)) {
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
                            int above = from.y - 0.5f * -Percent(FUN_000b3c68(self)->standReach) < 0.0f ? -1 : 1;
                            length = Clamp(length + 0.5f * (COURT_LENGTH * -(float)above), DAT_002d4674, DAT_002d4678);
                            to = from;
                            to.x += self->side.x * (length * FUN_0000bf34(angle));
                            to.z += self->side.z * (length * FUN_0000bc34(angle));
                            to.y = -DAT_003386b0->ball->radius;
                            Vec4 way = (to - from).Normalized();
                            Vec4 targets[2];
                            int count = 0;
                            if (DAT_00338b44->IsDouble()) {
                                targets[count++] = *FUN_00093838(DAT_003386b0->players[(self->slot + 2) % PLAYER_COUNT]->model) + Vec4(0.0f, 1.0f - 1.8f, 0.0f, 0.0f);
                            }
                            targets[count++] = DAT_003402a0->Pos() + Vec4(0.0f, 1.2f - 1.6f, 0.0f, 0.0f);
                            People *people = FUN_00133e98(DAT_003402a0);
                            int others = people->Count();
                            int all = count + others;
                            for (int i = 0; i < all; i++) {
                                Vec4 body = i < count ? targets[i] : people->data[i - count];
                                Vec4 toBody = (body - from).Normalized();
                                if (Dot(way, toBody) > FUN_0000bc34(ANGLE_15) && RandomUnit() < 0.5f) {
                                    float distance = Length(body - from);
                                    distance = Clamp(distance + (RandomUnit() - 0.5f), DAT_002d467c, DAT_002d4680);
                                    to = from + Along(toBody, distance);
                                    to.w = 1.0f;
                                    break;
                                }
                            }
                        }
                        if (self == FUN_0008882c(DAT_003386b0) && ball->bounces == 0 && course.bounces.Count() > 0) {
                            Vec4 bounce = course.bounces.at(0).pos;
                            if (FlatSquare(bounce - ball->Pos()) < 4.0f) {
                                Vec4 spot = bounce * DAT_003386b0->players[self->slot ^ 1]->Side();
                                bool serve = DAT_00338b44->phase == 1;
                                float middle = 0.0f;
                                if (serve)
                                    middle = 0.5f * (HALF_WIDTH * (float)-DAT_00338b44->serveSide);
                                int away = spot.x - middle < 0.0f ? -1 : 1;
                                float inside = DAT_002d4364;
                                spot.x -= inside * (float)away;
                                if (spot.z > SERVICE_LENGTH)
                                    spot.z -= inside;
                                if (!FUN_000ddd64(DAT_00338b44, &spot, serve))
                                    FUN_001b5640(DAT_003386b0->sounds, SOUND_NEAR_LINE);
                            }
                        }
                        if (self->m_ShotAutoType != SHOT_NET && self->side.z * (to.z - from.z) < 1.0f) {
                            Vec4 dir = self->target;
                            dir.x += self->push.x * self->side.x;
                            dir -= from;
                            dir.Normalize();
                            Vec4 spot = from + dir * 1.0f;
                            to.x = spot.x;
                            to.z = spot.z;
                        }
                        bool special = wild != SHOT_AUTO_TYPE_NUM;
                        FUN_000ae774(self, &from, &to, self->m_ShotButtonType, special ? wild : self->m_ShotAutoType, self->timing, input,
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
                    FUN_000b1e34(self, miss, 0);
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
                        FUN_000b237c(self, animNoA, false, 0.0f, animNoB, false, 0.0f, true, 0, 0, 0.0f);
                }
            }
            if (IsRallyLive() && self->m_ShotAutoType != SHOT_SPECIAL) {
                if (self->m_ShotAutoType == SHOT_SMASH) {
                    self->effort += FRAME_RATE * DAT_00341350 / FRAME_RATE;
                } else {
                    float rate = 1.0f;
                    if (hit) {
                        switch (self->m_ShotButtonType) {
                        case SHOT_BUTTON_TYPE_FLAT:
                            rate = Percent(DAT_0034133c);
                            break;
                        case SHOT_BUTTON_TYPE_SLICE:
                            rate = Percent(DAT_00341340);
                            break;
                        case SHOT_BUTTON_TYPE_LOB:
                            rate = Percent(DAT_00341344);
                            break;
                        }
                    }
                    self->effort += FRAME_RATE * rate / FRAME_RATE * (float)self->m_MovableFrame;
                }
            }
        }
    }

    if (self->swinging && (self->model->Frame() >= (float)self->m_MovableFrame || FUN_00093b00(self->model, -1))) {
        switch (self->model->Motion()) {
        case 118:
            FUN_000b21f4(self, 62);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        case 120:
            FUN_000b21f4(self, 63);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        case 122:
            FUN_000b21f4(self, 64);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        case 124:
            FUN_000b21f4(self, 65);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        case 126:
            FUN_000b21f4(self, 66);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        case 128:
            FUN_000b21f4(self, 67);
            FUN_00093524(self->model, 2.0f);
            FUN_00093654(self->model);
            break;
        default:
            self->swingWanted = 0;
            self->swinging = 0;
            self->runFrames = 0;
            self->framesToHit = 0;
            self->framesLeft = (int)AtLeast(self->model->Rest(), DAT_002d4684);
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
