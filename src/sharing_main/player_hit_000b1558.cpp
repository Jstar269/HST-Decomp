/* HSTMATCH module=hstp_trans_main.prx start=0x000b1558 end=0x000b3d2c symbol=FUN_000b1558 lang=c++ rodata=0x002cff58 data=0x0037ae84 */
/* Reconstruction by an AI agent: port of player_hit_000ae774.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Hits the ball: works out speed, lift and curve of a shot from the stats of the player, the button, the timing, the height
   and the way the ball came, starts the ball with them and sends the shot to the other consoles. */
#pragma inline_depth(8)
#include "hst/stat_calc.h"

#define FLT_MAX 3.4028235e38f
#define CENTI 0.01f
#define PI 3.1415927f
#define ANGLE_60 1.0471976f
#define RANDOM_MASK 0xfffff800
#define RANDOM_UNIT (1.0f / 2147483648.0f)
#define FRAME_RATE 30.0f
#define NET_LINE (-2.0f)
#define SERVICE_LINE (-7.0f * 0.9144f)
#define HALF_WIDTH (4.5f * 0.9144f)
#define MOTION_NONE (-1)
#define BLEND_COUNT 2
#define SKILL_SMASH 14
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

/* Button of a shot */
enum { SHOT_BUTTON_TYPE_FLAT, SHOT_BUTTON_TYPE_SLICE, SHOT_BUTTON_TYPE_LOB };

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
    SHOT_KIND_COUNT
};

struct StepInput;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4 operator-(const Vec4 &o) const;
} __attribute__((aligned(16)));

/* One of the two motions a model blends. */
struct TrackMotion {
    int motion;             /* 0x00 */
    char pad04[4];
    bool turned;            /* 0x08 */
    char pad09[0x10 - 9];
    float rate;             /* 0x10 */
    float at;               /* 0x14 */
    char pad18[0x34 - 0x18];
};

struct Track {
    char pad000[0xf0];
    TrackMotion motions[BLEND_COUNT];   /* 0x0f0 */
};

struct Model {
    char pad00[0x58];
    Track *track;           /* 0x58 */
    int Motion(int i) const { return track ? track->motions[i].motion : MOTION_NONE; }
    bool Turned(int i) const { return track ? track->motions[i].turned : false; }
    float At(int i) const { return track ? track->motions[i].at : 0.0f; }
    float Rate(int i) const { return track ? track->motions[i].rate : 1.0f; }
};

struct Random {
    unsigned seed;
    Random() : seed(1) {}
};

struct Player {
    char pad000[0x144];
    int team;               /* 0x144 */
    int slot;               /* 0x148 */
    char pad14c[0x150 - 0x14c];
    int hand;               /* 0x150 */
    StatMod *mod;           /* 0x154 */
    char pad158[0x168 - 0x158];
    Random random;          /* 0x168 */
    char pad16c[0x41c - 0x16c];
    int runFrames;          /* 0x41c */
    char pad420[0x440 - 0x420];
    int m_TiredLevel;       /* 0x440 */
    int slide;              /* 0x444 */
    char pad448[0x450 - 0x448];
    float m_LastMoveAngle;  /* 0x450 */
    char pad454[0x4cf - 0x454];
    unsigned char front;    /* 0x4cf forehand */
    char pad4d0[0x4d8 - 0x4d0];
    bool smash;             /* 0x4d8 */
    char pad4d9[0x4e0 - 0x4d9];
    unsigned char running;  /* 0x4e0 */
    char pad4e1[0x580 - 0x4e1];
    Vec4 pos;               /* 0x580 */
    char pad590[0x5a0 - 0x590];
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;               /* 0x010 */
    Vec4 Speed() const { return speed; }
    Vec4 speed;             /* 0x020 */
    char pad030[0x1d4 - 0x30];
    int bounces;            /* 0x1d4 */
    char pad1d8[0x238 - 0x1d8];
    int strokeButton;       /* 0x238 button of the shot before */
    int kind;               /* 0x23c kind of the shot before */
    unsigned char smashed;  /* 0x240 */
    char pad241[0x268 - 0x241];
    int point;              /* 0x268 */
};

struct Game {
    char pad00[0x88];
    Ball *ball;             /* 0x88 */
};

struct Rule {
    char pad00[0xac];
    int unkac;              /* 0xac */
};

struct PlayerSlot {
    char pad00[0x7f];
    unsigned char team;     /* 0x7f */
    char pad80[0x120 - 0x80];
};

/* Percentages of speed and lift for a ball hit high, in the middle and low. */
struct HeightRow {
    float lowSpeed;         /* 0x00 */
    float lowLift;          /* 0x04 */
    float base;             /* 0x08 */
    float baseLift;         /* 0x0c */
    float highSpeed;        /* 0x10 */
    float highLift;         /* 0x14 */
};

/* Shot as it is recorded and sent. */
struct ShotRecord {
    Vec4 pos;               /* 0x00 */
    Vec4 target;            /* 0x10 */
    float speed;            /* 0x20 */
    float lift;             /* 0x24 */
    float curve;            /* 0x28 */
    Random random;          /* 0x2c */
    char byBody : 1;        /* 0x30 */
    char team : 2;
    char slot : 3;
    short button : 3;
    char kind : 5;          /* 0x31 */
    char front : 2;
    char smash : 1;         /* 0x32 */
    char slide : 1;
    char deep : 1;
    short timing : 8;
    short point;            /* 0x34 */
    signed char voice;      /* 0x36 */
    unsigned char unk37;    /* 0x37 */
    char pad38[8];
    ShotRecord();
    void Set(short aPoint, const Vec4 &from, const Vec4 &to, short aTeam, short aSlot, short aButton, signed char aKind,
             int shotTiming, unsigned char aFront, bool aSmash, bool aSlide, bool aDeep, float aSpeed, float aLift,
             float aCurve, const Random &aRandom, int aVoice, signed char a37);
};

extern "C" {
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
extern const char DAT_0037a8b8[];       /* "false" */
extern const char DAT_0037ae28[];       /* "1 <= m_TiredLevel && m_TiredLevel <= 2" */
extern const char DAT_0037ae50[];       /* "-PI <= m_LastMoveAngle && m_LastMoveAngle <= +PI" */
extern const char DAT_0037ae94[];       /* "shotButtonType == SHOT_BUTTON_TYPE_SLICE" */
extern const char DAT_0037aec0[];       /* "base != +FLT_MAX" */
extern const char DAT_002d01bc[];       /* the format above, in OnlineGame.h */
extern const char DAT_002d0190[];       /* "-128 <= shotTiming && shotTiming <= +127" */
extern const char DAT_002d0180[];       /* "OnlineGame.h" */
void FUN_00097e3c(const char *, ...);
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern int DAT_003f3aac;
extern PlayerSlot DAT_003eaaf0[];
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern float DAT_003ea530[];
extern HeightRow DAT_003ea750[];
/* tuning values, most of them in percent */
extern const float DAT_0037acb8;
extern const float DAT_0037acbc;
extern const float DAT_0037ade8;
extern const float DAT_0037adec;
extern const float DAT_0037adf0;
extern const float DAT_0037adf4;
extern const float DAT_0037adf8;
extern const float DAT_0037adfc;
extern const float DAT_0037ae00;
extern const float DAT_0037ae04;
extern const float DAT_0037ae08;
extern const float DAT_0037ae0c;
extern const float DAT_0037ae10;
extern const float DAT_0037ae14;
extern const float DAT_0037ae18;
extern const float DAT_0037ae1c;
extern const float DAT_0037ae20;
extern const float DAT_0037ae24;
extern float DAT_003ea464;
extern float DAT_003ea468;
extern float DAT_003ea46c;
extern float DAT_003ea470;
extern float DAT_003ea474;
extern float DAT_003ea478;
extern float DAT_003ea47c;
extern float DAT_003ea480;
extern float DAT_003ea484;
extern float DAT_003ea488;
extern float DAT_003ea48c;
extern float DAT_003ea490;
extern float DAT_003ea494;
extern float DAT_003ea498;
extern float DAT_003ea49c;
extern float DAT_003ea4a0;
extern float DAT_003ea4a4;
extern float DAT_003ea4a8;
extern float DAT_003ea4ac;
extern float DAT_003ea4b0;
extern float DAT_003ea4f4;
extern float DAT_003ea4f8;
extern float DAT_003ea4fc;
extern float DAT_003ea53c;
extern float DAT_003ea550;
extern float DAT_003ea554;
extern float DAT_003ea558;
extern float DAT_003ea55c;
extern float DAT_003ea560;
extern float DAT_003ea564;
extern float DAT_003ea568;
extern float DAT_003ea56c;
extern float DAT_003ea570;
extern float DAT_003ea574;
extern float DAT_003ea578;
extern float DAT_003ea57c;
extern float DAT_003ea580;
extern float DAT_003ea584;
extern float DAT_003ea648;
extern float DAT_003ea64c;
extern float DAT_003ea654;
extern float DAT_003ea694;
extern float DAT_003ea698;
extern float DAT_003ea6a0;
extern float DAT_003ea6a4;
extern float DAT_003ea6b0;
extern float DAT_003ea6b4;
extern float DAT_003ea6b8;
extern float DAT_003ea6bc;
extern float DAT_003ea6c4;
extern float DAT_003ea6c8;
extern float DAT_003ea6d0;
extern float DAT_003ea6d4;
extern float DAT_003ea6d8;
extern float DAT_003ea6dc;
extern float DAT_003ea6e0;
extern float DAT_003ea6e4;
extern float DAT_003ea6e8;
extern float DAT_003ea6ec;
extern float DAT_003ea7cc;
extern float DAT_003ea7d0;
extern float DAT_003ea7d4;
extern float DAT_003ea7d8;
extern float DAT_003ea7dc;
extern float DAT_003ea7e0;
extern float DAT_003ea7e4;
extern float DAT_003ea7e8;
extern float DAT_003ea7ec;
extern float DAT_003ea7f0;
extern float DAT_003ea7f4;
extern float DAT_003ea7f8;
extern float DAT_003ea804;
extern float DAT_003ea808;
extern float DAT_003ea80c;
extern float DAT_003ea810;
extern float DAT_003ea83c;
extern float DAT_003ea840;
StatRec *FUN_000b6e80(Player *);
float FUN_00170038(StatRec *, StatMod *);
float FUN_00170810(StatRec *, StatMod *);
float FUN_000b0d78(Player *, int, int, int, int, int);
int FUN_000dfc74(Rule *, int);
bool FUN_0025e0c0(int, int, int);
float FUN_000b01d8(Player *, float *, float *, float *, float *, int, int, const Vec4 *);
unsigned FUN_0001342c();
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
float FUN_0000c9dc(float, float);
void FUN_000b07f0(Player *, float *, float *, const StepInput *);
void FUN_00097e3c(const char *, ...);
int FUN_000b43f0(Player *, int *, int *);
void FUN_000b53d0(Player *, int, bool, float, int, bool, float, bool, int, int, float);
void FUN_000956c4(Model *, int, float);
void FUN_00095578(Model *);
void FUN_000114c0(void *, int, int);
void FUN_00054e7c(Vec4 *, const Vec4 *);
void FUN_000a2a0c(Random *, const Random *);
void FUN_000b3d2c(Player *, ShotRecord *, bool, int);
void FUN_000986c0(Player *, ShotRecord *);
float fabsf(float);
float sqrtf(float);
}

inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_0002245c(&r, this, &o); return r; }

inline float Percent(const float &v) { return CENTI * v; }
inline float Lerp(const float &a, const float &b, const float &t) { return a + t * (b - a); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline const float &Min(const float &a, const float &b) { return b < a ? b : a; }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline Vec4 WayTo(const Vec4 &from, const Vec4 &to) { return to - from; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline float RandomBetween(float lo, float hi) { return lo + RANDOM_UNIT * (hi - lo) * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

inline ShotRecord::ShotRecord() { FUN_000114c0(this, 0, sizeof(ShotRecord)); }

inline void ShotRecord::Set(short aPoint, const Vec4 &from, const Vec4 &to, short aTeam, short aSlot, short aButton,
                            signed char aKind, int shotTiming, unsigned char aFront, bool aSmash, bool aSlide, bool aDeep,
                            float aSpeed, float aLift, float aCurve, const Random &aRandom, int aVoice, signed char a37)
{
    byBody = 0;
    FUN_00054e7c(&pos, &from);
    FUN_00054e7c(&target, &to);
    speed = aSpeed;
    lift = aLift;
    curve = aCurve;
    team = aTeam;
    slot = aSlot;
    button = aButton;
    kind = aKind;
    point = aPoint;
    if (!(-128 <= shotTiming && shotTiming <= +127)) {
        FUN_00097e3c(DAT_002d01bc, DAT_002d0190, DAT_002d0180, 209);
        for (;;) {}
    }
    timing = shotTiming;
    front = aFront;
    smash = aSmash;
    slide = aSlide;
    deep = aDeep;
    FUN_000a2a0c(&random, &aRandom);
    voice = aVoice;
    unk37 = a37;
}

/* Height a ball is hit at when standing. */
static inline float StandHeight(Player *self)
{
    const StatRec *rec = FUN_000b6e80(self);
    return -Percent(rec->standReach);
}

static inline bool HasSkill(Player *self, int skill)
{
    if (FUN_000dfc74(DAT_003e1e84, 17) || FUN_000dfc74(DAT_003e1e84, 18) || FUN_000dfc74(DAT_003e1e84, 19))
        return true;
    return FUN_0025e0c0(DAT_003f3aac, skill, DAT_003eaaf0[self->slot].team);
}

static inline bool IsSlide(int shotType, int slide)
{
    if (shotType != SHOT_SERVE && shotType != SHOT_SPECIAL && slide != 0 && slide != 1)
        return true;
    return false;
}

static inline float SpeedLimit(int shotButtonType, int shotType, const Vec4 &from, const Vec4 &to, float speed, float lift)
{
    float limit = DAT_003ea560;
    switch (shotType) {
    case SHOT_STROKE:
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_SLICE:
        case SHOT_BUTTON_TYPE_LOB:
            limit = DAT_003ea564;
            break;
        }
        break;
    case SHOT_KIND_6:
        limit = DAT_003ea564;
        break;
    case SHOT_SMASH:
        limit = DAT_003ea568;
        break;
    case SHOT_SPECIAL:
        limit = DAT_003ea56c;
        break;
    case SHOT_NET: {
        limit = 60.0f;
        Vec4 way = to - from;
        FUN_00097e3c("FRAME %f %f %f\n", Length(way), speed, lift);
        break;
    }
    }
    return limit;
}

static inline int HeightRowOf(Player *self, int shotButtonType, int shotType)
{
    int row = 0;
    if (shotButtonType == SHOT_BUTTON_TYPE_FLAT) {
        if (self->pos.z >= SERVICE_LINE)
            row = 3;
        else
            row = 0;
    } else if (shotButtonType == SHOT_BUTTON_TYPE_SLICE) {
        if (shotType == SHOT_KIND_8 || shotType == SHOT_KIND_9)
            row = 3;
        else
            row = 1;
    } else if (shotButtonType == SHOT_BUTTON_TYPE_LOB) {
        row = 2;
    } else {
        ASSERT(false, DAT_0037a8b8, 11066)
    }
    return row;
}

inline float Far(float rate, float distance, float full) { return 1.0f - rate + rate * distance / full; }

/* Brings an angle back to -PI to PI. */
inline float WrapAngle(float angle)
{
    if (angle > PI)
        return FUN_0000c9dc(PI + angle, 2.0f * PI) - PI;
    return angle < -PI ? PI + FUN_0000c9dc(angle - PI, 2.0f * PI) : angle;
}

extern "C" void FUN_000b1558(Player *self, Vec4 from, Vec4 to, int shotButtonType, int shotType, int shotTiming,
                             const StepInput *input, bool special)
{
    Ball *ball = DAT_003e19f0->ball;
    int voice = -1;
    bool byDistance = true;
    bool byTiming = true;
    bool byHeight = true;
    bool byMove = true;
    bool slowSwing = false;
    bool byBounce = shotButtonType == SHOT_BUTTON_TYPE_FLAT;
    bool byTired = self->m_TiredLevel > 0;
    float speed = FUN_00170038(FUN_000b6e80(self), self->mod);
    float lift = FUN_00170810(FUN_000b6e80(self), self->mod);
    float curve = lift;
    float curveAdd = 0.0f;
    float power = FUN_000b0d78(self, shotButtonType, shotType, self->smash, self->front, self->slide);
    float strength = power / 150.0f;
    if (self->hand == 1)
        curve *= -1.0f;

    if (shotButtonType == SHOT_BUTTON_TYPE_FLAT && shotType != SHOT_SERVE && shotType != SHOT_SMASH) {
        float a = Percent(DAT_003ea6e8);
        float b = Percent(DAT_003ea6ec);
        if (ball->kind != 2) {
            if (ball->strokeButton == 1) {
                a = Percent(DAT_003ea6d0);
                b = Percent(DAT_003ea6d4);
            } else if (ball->strokeButton == 2 && ball->kind != 1) {
                a = Percent(DAT_003ea6d8);
                b = Percent(DAT_003ea6dc);
            } else if (!ball->smashed && !(ball->kind == 1 && ball->strokeButton == 2)) {
                a = Percent(DAT_003ea6e0);
                b = Percent(DAT_003ea6e4);
            }
        }
        speed *= a;
        lift *= b;
        curve *= b;
    }
    if (self->smash) {
        switch (shotType) {
        case SHOT_KIND_6:
            if (HasSkill(self, SKILL_SMASH))
                curveAdd = Percent(DAT_003ea7f8);
            else
                curveAdd = Percent(DAT_003ea7f4);
            break;
        case SHOT_STROKE:
            switch (shotButtonType) {
            case SHOT_BUTTON_TYPE_SLICE:
                curveAdd = HasSkill(self, SKILL_SMASH) ? Percent(DAT_003ea7e0) : Percent(DAT_003ea7dc);
                break;
            }
            break;
        }
    }

    switch (shotType) {
    default:
        ASSERT(false, DAT_0037a8b8, 10666)
    case SHOT_STROKE:
        switch (shotButtonType) {
        default:
            ASSERT(false, DAT_0037a8b8, 10675)
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(FUN_000b6e80(self)->speedD0);
            lift *= Percent(FUN_000b6e80(self)->liftD4);
            curve *= Percent(FUN_000b6e80(self)->curveD8);
            voice = 0;
            slowSwing = true;
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed = FUN_000b6e80(self)->speedE4;
            lift = Lerp(DAT_003ea574, DAT_003ea570, strength);
            curve *= curveAdd + Percent(FUN_000b6e80(self)->curveE8);
            voice = 1;
            byTiming = false;
            byMove = false;
            byTired = false;
            break;
        case SHOT_BUTTON_TYPE_LOB:
            speed = FUN_000b6e80(self)->speedF4;
            lift = Lerp(DAT_003ea57c, DAT_003ea578, strength);
            curve *= Percent(FUN_000b6e80(self)->curveF8);
            voice = 0;
            byTiming = false;
            byMove = false;
            byTired = false;
            break;
        }
        break;
    case SHOT_SERVE: {
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(FUN_000b6e80(self)->speed1E0);
            lift *= Percent(FUN_000b6e80(self)->lift1E4);
            curve *= Percent(FUN_000b6e80(self)->curve1E8);
            voice = 2;
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(FUN_000b6e80(self)->speed1F4);
            lift *= Percent(FUN_000b6e80(self)->lift1F8);
            curve *= Percent(FUN_000b6e80(self)->curve1FC);
            voice = 1;
            break;
        case SHOT_BUTTON_TYPE_LOB:
            speed *= Percent(FUN_000b6e80(self)->speed208);
            lift *= Percent(FUN_000b6e80(self)->lift20C);
            curve *= Percent(FUN_000b6e80(self)->curve210);
            voice = 3;
            break;
        }
        byDistance = false;
        byTiming = false;
        byHeight = false;
        byMove = false;
        byBounce = false;
        float a, b, low, high;
        float off = FUN_000b01d8(self, &a, &b, &low, &high, shotButtonType, shotType, &from);
        if (off != 0.0f) {
            float speedRate, liftRate;
            if (off > 0.0f) {
                speedRate = Percent(DAT_003ea6b8);
                liftRate = Percent(DAT_003ea6bc);
            } else {
                speedRate = Percent(DAT_003ea6c4);
                liftRate = Percent(DAT_003ea6c8);
            }
            off = fabsf(off);
            liftRate = Lerp(DAT_0037adec, liftRate, off);
            speed *= Lerp(DAT_0037ade8, speedRate, off);
            lift *= liftRate;
            curve *= liftRate;
        }
        break;
    }
    case SHOT_SMASH:
        speed *= Percent(FUN_000b6e80(self)->speed1CC);
        lift *= Percent(FUN_000b6e80(self)->lift1D0);
        curve *= Percent(FUN_000b6e80(self)->curve1D4);
        voice = 3;
        byBounce = false;
        break;
    case SHOT_KIND_3:
        speed *= Percent(FUN_000b6e80(self)->speed174);
        lift *= Percent(FUN_000b6e80(self)->lift178);
        curve *= Percent(FUN_000b6e80(self)->curve17C);
        voice = 0;
        slowSwing = true;
        break;
    case SHOT_KIND_4:
        speed *= Percent(FUN_000b6e80(self)->speed19C);
        lift *= Percent(FUN_000b6e80(self)->lift1A0);
        curve *= Percent(FUN_000b6e80(self)->curve1A4);
        voice = 0;
        break;
    case SHOT_KIND_5:
        speed *= Percent(FUN_000b6e80(self)->speed1B4);
        lift *= Percent(FUN_000b6e80(self)->lift1B8);
        curve *= Percent(FUN_000b6e80(self)->curve1BC);
        voice = 0;
        break;
    case SHOT_KIND_6:
        speed = FUN_000b6e80(self)->speed18C;
        lift = Lerp(DAT_003ea584, DAT_003ea580, strength);
        curve *= curveAdd + Percent(FUN_000b6e80(self)->curve190);
        voice = 1;
        byTiming = false;
        byMove = false;
        byTired = false;
        break;
    case SHOT_KIND_8:
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(FUN_000b6e80(self)->speed104);
            lift *= Percent(FUN_000b6e80(self)->lift108);
            curve *= Percent(FUN_000b6e80(self)->curve10C);
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(Lerp(FUN_000b6e80(self)->speed104, FUN_000b6e80(self)->speed11C, strength));
            lift *= Percent(Lerp(FUN_000b6e80(self)->lift108, FUN_000b6e80(self)->lift120, strength));
            curve *= Percent(Lerp(FUN_000b6e80(self)->curve10C, FUN_000b6e80(self)->curve124, strength));
            byMove = false;
            break;
        default:
            ASSERT(false, DAT_0037a8b8, 10823)
        }
        voice = 0;
        byBounce = false;
        break;
    case SHOT_KIND_9: {
        float back = Clamp(fabsf((from.z * self->side.z - NET_LINE) / (SERVICE_LINE - NET_LINE)), DAT_0037acb8, DAT_0037acbc);
        float reach = Lerp(FUN_000b6e80(self)->height144, FUN_000b6e80(self)->height140, back);
        float up = Clamp(from.y / (Percent(reach) * StandHeight(self)), DAT_0037adf0, DAT_0037adf4);
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(Lerp(FUN_000b6e80(self)->speed130, FUN_000b6e80(self)->speed104, up));
            lift *= Percent(Lerp(FUN_000b6e80(self)->lift134, FUN_000b6e80(self)->lift108, up));
            curve *= Percent(Lerp(FUN_000b6e80(self)->curve138, FUN_000b6e80(self)->curve10C, up));
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(Lerp(FUN_000b6e80(self)->speed14C, FUN_000b6e80(self)->speed11C, up));
            lift *= Percent(Lerp(FUN_000b6e80(self)->lift150, FUN_000b6e80(self)->lift120, up));
            curve *= Percent(Lerp(FUN_000b6e80(self)->curve154, FUN_000b6e80(self)->curve124, up));
            byMove = false;
            break;
        default:
            ASSERT(false, DAT_0037a8b8, 10849)
        }
        voice = 0;
        byBounce = false;
        break;
    }
    case SHOT_KIND_10:
        speed *= Percent(FUN_000b6e80(self)->speed160);
        lift *= Percent(FUN_000b6e80(self)->lift164);
        curve *= Percent(FUN_000b6e80(self)->curve168);
        voice = 0;
        byBounce = false;
        break;
    case SHOT_SPECIAL:
        speed *= Percent(RandomBetween(FUN_000b6e80(self)->speedMinAC, FUN_000b6e80(self)->speedMaxB0));
        lift *= Percent(RandomBetween(FUN_000b6e80(self)->liftMinB4, FUN_000b6e80(self)->liftMaxB8));
        voice = 0;
        byHeight = false;
        curve = 0.0f;
        break;
    case SHOT_KIND_7:
        speed *= Percent(FUN_000b6e80(self)->speed9C);
        lift *= Percent(FUN_000b6e80(self)->liftA0);
        voice = 0;
        curve = 0.0f;
        break;
    case SHOT_NET: {
        speed *= Percent(RandomBetween(FUN_000b6e80(self)->speedMinAC, FUN_000b6e80(self)->speedMaxB0));
        Vec4 way = WayTo(from, to);
        if (way.x == 0.0f && way.y == 0.0f && way.z == 0.0f)
            way.z = 1.0f;
        speed *= FlatLength(way) / Length(way);
        lift *= Percent(RandomBetween(FUN_000b6e80(self)->liftMinB4, FUN_000b6e80(self)->liftMaxB8));
        voice = 4;
        byDistance = false;
        byTiming = false;
        byHeight = false;
        byMove = false;
        byBounce = false;
        byTired = false;
        curve = 0.0f;
        break;
    }
    }

    float fullSpeed = speed;
    if (!self->front) {
        switch (shotType) {
        case SHOT_SERVE:
        case SHOT_SMASH:
        case SHOT_NET:
            break;
        case SHOT_KIND_8:
        case SHOT_KIND_9:
        case SHOT_KIND_10: {
            float rate = Percent(FUN_000b6e80(self)->highBackLift);
            speed *= Percent(FUN_000b6e80(self)->highBackSpeed);
            lift *= rate;
            curve *= -rate;
            break;
        }
        default: {
            float rate = Percent(FUN_000b6e80(self)->backLift);
            if (byTiming) {
                speed *= Percent(FUN_000b6e80(self)->backSpeed);
                lift *= rate;
            }
            curve *= -rate;
            break;
        }
        }
    }
    if (byTired) {
        ASSERT(1 <= self->m_TiredLevel && self->m_TiredLevel <= 2, DAT_0037ae28, 10944)
        float rate = Percent(DAT_003ea530[self->m_TiredLevel]);
        speed *= rate;
        lift *= rate;
        curve *= rate;
    }
    if (byMove && self->slide != 0 && self->slide != 1) {
        float rate = 0.0f;
        ASSERT(-PI <= self->m_LastMoveAngle && self->m_LastMoveAngle <= +PI, DAT_0037ae50, 10960)
        float angle = self->m_LastMoveAngle;
        if (fabsf(angle) < ANGLE_60) {
            rate = Percent(DAT_003ea4f8);
        } else {
            angle = WrapAngle(angle - PI);
            if (fabsf(angle) < ANGLE_60)
                rate = Percent(DAT_003ea4fc);
        }
        if (rate != 0.0f) {
            speed *= rate;
            lift *= rate;
            curve *= rate;
        }
    }
    if (byBounce) {
        float speedRate = 1.0f;
        float liftRate = 1.0f;
        if (ball->bounces == 0) {
            speedRate = Percent(DAT_003ea694);
            liftRate = Percent(DAT_003ea698);
        } else if (ball->speed.y >= 0.0f) {
            speedRate = Percent(DAT_003ea6a0);
            liftRate = Percent(DAT_003ea6a4);
        }
        speed *= speedRate;
        lift *= liftRate;
        curve *= liftRate;
    }
    if (byTiming && shotTiming != 0 && DAT_003ea5c4 >= shotTiming && shotTiming >= DAT_003ea5c8) {
        float t, speedRate, liftRate;
        if (shotTiming > 0) {
            t = (float)shotTiming / (float)DAT_003ea5c4;
            speedRate = Percent(FUN_000b6e80(self)->earlySpeed);
            liftRate = Percent(FUN_000b6e80(self)->earlyLift);
        } else {
            t = (float)shotTiming / (float)DAT_003ea5c8;
            speedRate = Percent(FUN_000b6e80(self)->lateSpeed);
            liftRate = Percent(FUN_000b6e80(self)->lateLift);
        }
        speed *= Lerp(DAT_0037adf8, speedRate, t);
        lift *= Lerp(DAT_0037adfc, liftRate, t);
        curve *= Lerp(DAT_0037ae00, liftRate, t);
    }
    if (byHeight) {
        float over = from.y;
        float base = Percent(DAT_003ea53c) * StandHeight(self);
        over -= base;
        int row = HeightRowOf(self, shotButtonType, shotType);
        float speedBase = Percent(DAT_003ea750[row].base);
        float liftBase = Percent(DAT_003ea750[row].baseLift);
        float speedLow = Percent(DAT_003ea750[row].lowSpeed);
        float liftLow = Percent(DAT_003ea750[row].lowLift);
        float speedHigh = Percent(DAT_003ea750[row].highSpeed);
        float liftHigh = Percent(DAT_003ea750[row].highLift);
        float speedRate, liftRate;
        if (over > 0.0f) {
            float t = Clamp(over / -base, DAT_0037ae04, DAT_0037ae08);
            speedRate = Lerp(speedBase, speedLow, t);
            liftRate = Lerp(liftBase, liftLow, t);
        } else {
            float t = Clamp(over / (-Percent(FUN_000b6e80(self)->jumpReach) - base), DAT_0037ae0c, DAT_0037ae10);
            speedRate = Lerp(speedBase, speedHigh, t);
            liftRate = Lerp(liftBase, liftHigh, t);
        }
        speed *= speedRate;
        lift *= liftRate;
        curve *= liftRate;
    }
    float aimSide, aimLength;
    FUN_000b07f0(self, &aimSide, &aimLength, input);
    if (aimSide == 0.0f && ABS(shotTiming) <= 0 && shotType != SHOT_SERVE && shotButtonType == SHOT_BUTTON_TYPE_FLAT) {
        float rate = Lerp(DAT_0037ae18, Percent(DAT_003ea4f4), Min(DAT_0037ae14, fabsf(from.x) / HALF_WIDTH));
        speed *= rate;
        lift *= rate;
        curve *= rate;
    }
    if (self->smash) {
        bool plain = true;
        switch (shotType) {
        case SHOT_KIND_6:
            plain = false;
            if (HasSkill(self, SKILL_SMASH)) {
                float a = Percent(DAT_003ea7e8);
                float b = Percent(DAT_003ea7f0);
                speed *= a;
                lift *= b;
            } else {
                float a = Percent(DAT_003ea7e4);
                float b = Percent(DAT_003ea7ec);
                speed *= a;
                lift *= b;
            }
            break;
        case SHOT_STROKE:
            switch (shotButtonType) {
            case SHOT_BUTTON_TYPE_SLICE:
                plain = false;
                if (HasSkill(self, SKILL_SMASH)) {
                    float a = Percent(DAT_003ea7d0);
                    float b = Percent(DAT_003ea7d8);
                    speed *= a;
                    lift *= b;
                } else {
                    float a = Percent(DAT_003ea7cc);
                    float b = Percent(DAT_003ea7d4);
                    speed *= a;
                    lift *= b;
                }
                break;
            case SHOT_BUTTON_TYPE_LOB:
                plain = false;
                if (HasSkill(self, SKILL_SMASH)) {
                    float a = Percent(DAT_003ea808);
                    float b = Percent(DAT_003ea810);
                    speed *= a;
                    lift *= b;
                } else {
                    float a = Percent(DAT_003ea804);
                    float b = Percent(DAT_003ea80c);
                    speed *= a;
                    lift *= b;
                }
                break;
            }
            break;
        }
        if (plain) {
            if (HasSkill(self, SKILL_SMASH)) {
                float a = Percent(DAT_003ea558);
                float b = Percent(DAT_003ea55c);
                speed *= a;
                lift *= b;
            } else {
                float a = Percent(DAT_003ea550);
                float b = Percent(DAT_003ea554);
                speed *= a;
                lift *= b;
            }
        }
        voice = 5;
    }
    if (self->running) {
        float t = (float)self->runFrames / DAT_003ea654;
        float liftRate = Lerp(DAT_0037ae20, Percent(DAT_003ea64c), t);
        speed *= Lerp(DAT_0037ae1c, Percent(DAT_003ea648), t);
        lift *= liftRate;
        curve *= liftRate;
    }
    if (shotType != SHOT_SMASH && shotType != SHOT_NET && shotType != SHOT_SPECIAL)
        speed = Clamp(speed, Percent(fullSpeed * DAT_003ea83c), Percent(fullSpeed * DAT_003ea840));

    float limit = SpeedLimit(shotButtonType, shotType, from, to, speed, lift);
    float ballSpeed = speed < limit ? limit : speed;

    if (byDistance) {
        float distance = FlatLength(WayTo(from, to));
        float full = FLT_MAX, speedRate, liftRate;
        if (shotType == SHOT_STROKE && shotButtonType == SHOT_BUTTON_TYPE_LOB) {
            full = Percent(DAT_003ea468);
            speedRate = DAT_003ea48c;
            liftRate = DAT_003ea490;
        } else if (shotType == SHOT_STROKE && shotButtonType == SHOT_BUTTON_TYPE_SLICE) {
            full = Percent(DAT_003ea474);
            speedRate = DAT_003ea484;
            liftRate = DAT_003ea488;
        } else if (shotType == SHOT_KIND_6) {
            ASSERT(shotButtonType == SHOT_BUTTON_TYPE_SLICE, DAT_0037ae94, 11266)
            full = Percent(DAT_003ea478);
            speedRate = DAT_003ea494;
            liftRate = DAT_003ea498;
        } else if (shotType == SHOT_KIND_8) {
            full = Percent(DAT_003ea46c);
            speedRate = DAT_003ea49c;
            liftRate = DAT_003ea4a0;
        } else if (shotType == SHOT_KIND_10) {
            full = Percent(DAT_003ea46c);
            speedRate = DAT_003ea4a4;
            liftRate = DAT_003ea4a8;
        } else if (shotType == SHOT_SMASH) {
            full = Percent(DAT_003ea470);
            speedRate = DAT_003ea4ac;
            liftRate = DAT_003ea4b0;
            distance = FlatLength(from);
        } else {
            full = Percent(DAT_003ea464);
            speedRate = DAT_003ea47c;
            liftRate = DAT_003ea480;
        }
        ASSERT(full != +FLT_MAX, DAT_0037aec0, 11296)
        speedRate = 1.0f - speedRate + speedRate * distance / full;
        float rate = 1.0f - liftRate + liftRate * distance / full;
        ballSpeed *= speedRate;
        lift *= rate;
        curve *= rate;
    }
    if (slowSwing && !special && ballSpeed / fullSpeed < 0.5f) {
        int motion = self->model->Motion(0);
        int next = self->model->Motion(1);
        if (FUN_000b43f0(self, &motion, &next)) {
            bool turned[BLEND_COUNT];
            float at[BLEND_COUNT];
            float rate[BLEND_COUNT];
            for (int i = 0; i < BLEND_COUNT; i++) {
                turned[i] = self->model->Turned(i);
                at[i] = self->model->At(i);
                rate[i] = self->model->Rate(i);
            }
            FUN_000b53d0(self, motion, turned[0], at[0], next, turned[1], at[1], false, 0, 0, 0.0f);
            FUN_000956c4(self->model, 0, rate[0]);
            FUN_000956c4(self->model, 1, rate[1]);
            FUN_00095578(self->model);
        }
    }
    if (shotType == SHOT_KIND_6) {
        float come = FlatLength(ball->Speed()) / FRAME_RATE;
        float share = Percent(DAT_003ea6b4);
        float longer = share * (come - ballSpeed * (1.0f / 108.0f)) * Percent(100.0f - power / 2.0f);
        longer = Clamp(longer, DAT_0037ae24, Percent(DAT_003ea6b0));
        to.z += longer * self->side.z;
    }
    if (special)
        shotType = SHOT_SPECIAL;
    bool slide = IsSlide(shotType, self->slide);
    bool deep = self->pos.z >= SERVICE_LINE;
    ShotRecord shot;
    shot.Set(ball->point, from, to, self->team, self->slot, shotButtonType, shotType, shotTiming, self->front, self->smash,
             slide, deep, ballSpeed, lift, curve, self->random, voice, DAT_003e1e84->unkac);
    FUN_000b3d2c(self, &shot, true, 0);
    FUN_000986c0(self, &shot);
}
