/* HSTMATCH module=EBOOT.BIN start=0x000ae774 end=0x000b0d40 symbol=FUN_000ae774 lang=c++ rodata=0x002bff6c data=0x002d4764 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Hits the ball: works out speed, lift and curve of a shot from the stats of the player, the button, the timing, the height
   and the way the ball came, starts the ball with them and sends the shot to the other consoles. */
#pragma inline_depth(8)
#include "hst/stat_calc.h"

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
             short aTiming, unsigned char aFront, bool aSmash, bool aSlide, bool aDeep, float aSpeed, float aLift,
             float aCurve, const Random &aRandom, int aVoice, int a37);
};

extern "C" {
extern Game *DAT_003386b0;
extern Rule *DAT_00338b44;
extern int DAT_0034a77c;
extern PlayerSlot DAT_003417b8[];
extern int DAT_00341284;
extern int DAT_00341288;
extern float DAT_003411f0[];
extern HeightRow DAT_00341410[];
/* tuning values, most of them in percent */
extern const float DAT_002d46b0;
extern const float DAT_002d46b4;
extern const float DAT_002d4724;
extern const float DAT_002d4728;
extern const float DAT_002d472c;
extern const float DAT_002d4730;
extern const float DAT_002d4734;
extern const float DAT_002d4738;
extern const float DAT_002d473c;
extern const float DAT_002d4740;
extern const float DAT_002d4744;
extern const float DAT_002d4748;
extern const float DAT_002d474c;
extern const float DAT_002d4750;
extern const float DAT_002d4754;
extern const float DAT_002d4758;
extern const float DAT_002d475c;
extern const float DAT_002d4760;
extern float DAT_00341124;
extern float DAT_00341128;
extern float DAT_0034112c;
extern float DAT_00341130;
extern float DAT_00341134;
extern float DAT_00341138;
extern float DAT_0034113c;
extern float DAT_00341140;
extern float DAT_00341144;
extern float DAT_00341148;
extern float DAT_0034114c;
extern float DAT_00341150;
extern float DAT_00341154;
extern float DAT_00341158;
extern float DAT_0034115c;
extern float DAT_00341160;
extern float DAT_00341164;
extern float DAT_00341168;
extern float DAT_0034116c;
extern float DAT_00341170;
extern float DAT_003411b4;
extern float DAT_003411b8;
extern float DAT_003411bc;
extern float DAT_003411fc;
extern float DAT_00341210;
extern float DAT_00341214;
extern float DAT_00341218;
extern float DAT_0034121c;
extern float DAT_00341220;
extern float DAT_00341224;
extern float DAT_00341228;
extern float DAT_0034122c;
extern float DAT_00341230;
extern float DAT_00341234;
extern float DAT_00341238;
extern float DAT_0034123c;
extern float DAT_00341240;
extern float DAT_00341244;
extern float DAT_00341308;
extern float DAT_0034130c;
extern float DAT_00341314;
extern float DAT_00341354;
extern float DAT_00341358;
extern float DAT_00341360;
extern float DAT_00341364;
extern float DAT_00341370;
extern float DAT_00341374;
extern float DAT_00341378;
extern float DAT_0034137c;
extern float DAT_00341384;
extern float DAT_00341388;
extern float DAT_00341390;
extern float DAT_00341394;
extern float DAT_00341398;
extern float DAT_0034139c;
extern float DAT_003413a0;
extern float DAT_003413a4;
extern float DAT_003413a8;
extern float DAT_003413ac;
extern float DAT_0034148c;
extern float DAT_00341490;
extern float DAT_00341494;
extern float DAT_00341498;
extern float DAT_0034149c;
extern float DAT_003414a0;
extern float DAT_003414a4;
extern float DAT_003414a8;
extern float DAT_003414ac;
extern float DAT_003414b0;
extern float DAT_003414b4;
extern float DAT_003414b8;
extern float DAT_003414c4;
extern float DAT_003414c8;
extern float DAT_003414cc;
extern float DAT_003414d0;
extern float DAT_003414fc;
extern float DAT_00341500;
StatRec *FUN_000b3c68(Player *);
float FUN_00163aac(StatRec *, StatMod *);
float FUN_00164080(StatRec *, StatMod *);
float FUN_000ae050(Player *, int, int, int, int, int);
int FUN_000dbc54(Rule *, int);
bool FUN_0024de88(int, int, int);
float FUN_000ad6a0(Player *, float *, float *, float *, float *, int, int, const Vec4 *);
unsigned FUN_0001342c();
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
float FUN_0000c9c4(float, float);
void FUN_000adb10(Player *, float *, float *, const StepInput *);
void FUN_00096994(const char *, ...);
int FUN_000b1404(Player *, int *, int *);
void FUN_000b237c(Player *, int, bool, float, int, bool, float, bool, int, int, float);
void FUN_000937a0(Model *, int, float);
void FUN_00093654(Model *);
void FUN_000114c0(void *, int, int);
void FUN_00054330(Vec4 *, const Vec4 *);
void FUN_000a0400(Random *, const Random *);
void FUN_000b0d40(Player *, ShotRecord *, bool, int);
void FUN_00096588(Player *, ShotRecord *);
float fabsf(float);
float sqrtf(float);
}

inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_00022434(&r, this, &o); return r; }

inline float Percent(const float &v) { return CENTI * v; }
inline float Lerp(const float &a, const float &b, const float &t) { return a + t * (b - a); }
inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline const float &Min(const float &a, const float &b) { return b < a ? b : a; }
inline float FlatLength(const Vec4 &v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline Vec4 WayTo(const Vec4 &from, const Vec4 &to) { return to - from; }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }
inline float RandomBetween(float lo, float hi) { return lo + RANDOM_UNIT * (hi - lo) * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

inline ShotRecord::ShotRecord() { FUN_000114c0(this, 0, sizeof(ShotRecord)); }

inline void ShotRecord::Set(short aPoint, const Vec4 &from, const Vec4 &to, short aTeam, short aSlot, short aButton,
                            signed char aKind, short aTiming, unsigned char aFront, bool aSmash, bool aSlide, bool aDeep,
                            float aSpeed, float aLift, float aCurve, const Random &aRandom, int aVoice, int a37)
{
    byBody = 0;
    FUN_00054330(&pos, &from);
    FUN_00054330(&target, &to);
    speed = aSpeed;
    lift = aLift;
    curve = aCurve;
    team = aTeam;
    slot = aSlot;
    button = aButton;
    kind = aKind;
    point = aPoint;
    timing = aTiming;
    front = aFront;
    smash = aSmash;
    slide = aSlide;
    deep = aDeep;
    FUN_000a0400(&random, &aRandom);
    voice = aVoice;
    unk37 = a37;
}

/* Height a ball is hit at when standing. */
static inline float StandHeight(Player *self)
{
    const StatRec *rec = FUN_000b3c68(self);
    return -Percent(rec->standReach);
}

static inline bool HasSkill(Player *self, int skill)
{
    if (FUN_000dbc54(DAT_00338b44, 17) || FUN_000dbc54(DAT_00338b44, 18) || FUN_000dbc54(DAT_00338b44, 19))
        return true;
    return FUN_0024de88(DAT_0034a77c, skill, DAT_003417b8[self->slot].team);
}

static inline bool IsSlide(int shotType, int slide)
{
    if (shotType != SHOT_SERVE && shotType != SHOT_SPECIAL && slide != 0 && slide != 1)
        return true;
    return false;
}

static inline float SpeedLimit(int shotButtonType, int shotType, const Vec4 &from, const Vec4 &to, float speed, float lift)
{
    float limit = DAT_00341220;
    switch (shotType) {
    case SHOT_STROKE:
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_SLICE:
        case SHOT_BUTTON_TYPE_LOB:
            limit = DAT_00341224;
            break;
        }
        break;
    case SHOT_KIND_6:
        limit = DAT_00341224;
        break;
    case SHOT_SMASH:
        limit = DAT_00341228;
        break;
    case SHOT_SPECIAL:
        limit = DAT_0034122c;
        break;
    case SHOT_NET: {
        limit = 60.0f;
        Vec4 way = to - from;
        FUN_00096994("FRAME %f %f %f\n", Length(way), speed, lift);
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
    }
    return row;
}

inline float Far(float rate, float distance, float full) { return 1.0f - rate + rate * distance / full; }

/* Brings an angle back to -PI to PI. */
inline float WrapAngle(float angle)
{
    if (angle > PI)
        return FUN_0000c9c4(PI + angle, 2.0f * PI) - PI;
    return angle < -PI ? PI + FUN_0000c9c4(angle - PI, 2.0f * PI) : angle;
}

extern "C" void FUN_000ae774(Player *self, Vec4 from, Vec4 to, int shotButtonType, int shotType, int shotTiming,
                             const StepInput *input, bool special)
{
    Ball *ball = DAT_003386b0->ball;
    int voice = -1;
    bool byDistance = true;
    bool byTiming = true;
    bool byHeight = true;
    bool byMove = true;
    bool slowSwing = false;
    bool byBounce = shotButtonType == SHOT_BUTTON_TYPE_FLAT;
    bool byTired = self->m_TiredLevel > 0;
    float speed = FUN_00163aac(FUN_000b3c68(self), self->mod);
    float lift = FUN_00164080(FUN_000b3c68(self), self->mod);
    float curve = lift;
    float curveAdd = 0.0f;
    float power = FUN_000ae050(self, shotButtonType, shotType, self->smash, self->front, self->slide);
    float strength = power / 150.0f;
    if (self->hand == 1)
        curve *= -1.0f;

    if (shotButtonType == SHOT_BUTTON_TYPE_FLAT && shotType != SHOT_SERVE && shotType != SHOT_SMASH) {
        float a = Percent(DAT_003413a8);
        float b = Percent(DAT_003413ac);
        if (ball->kind != 2) {
            if (ball->strokeButton == 1) {
                a = Percent(DAT_00341390);
                b = Percent(DAT_00341394);
            } else if (ball->strokeButton == 2 && ball->kind != 1) {
                a = Percent(DAT_00341398);
                b = Percent(DAT_0034139c);
            } else if (!ball->smashed && !(ball->kind == 1 && ball->strokeButton == 2)) {
                a = Percent(DAT_003413a0);
                b = Percent(DAT_003413a4);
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
                curveAdd = Percent(DAT_003414b8);
            else
                curveAdd = Percent(DAT_003414b4);
            break;
        case SHOT_STROKE:
            switch (shotButtonType) {
            case SHOT_BUTTON_TYPE_SLICE:
                curveAdd = HasSkill(self, SKILL_SMASH) ? Percent(DAT_003414a0) : Percent(DAT_0034149c);
                break;
            }
            break;
        }
    }

    switch (shotType) {
    case SHOT_STROKE:
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(FUN_000b3c68(self)->speedD0);
            lift *= Percent(FUN_000b3c68(self)->liftD4);
            curve *= Percent(FUN_000b3c68(self)->curveD8);
            voice = 0;
            slowSwing = true;
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed = FUN_000b3c68(self)->speedE4;
            lift = Lerp(DAT_00341234, DAT_00341230, strength);
            curve *= curveAdd + Percent(FUN_000b3c68(self)->curveE8);
            voice = 1;
            byTiming = false;
            byMove = false;
            byTired = false;
            break;
        case SHOT_BUTTON_TYPE_LOB:
            speed = FUN_000b3c68(self)->speedF4;
            lift = Lerp(DAT_0034123c, DAT_00341238, strength);
            curve *= Percent(FUN_000b3c68(self)->curveF8);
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
            speed *= Percent(FUN_000b3c68(self)->speed1E0);
            lift *= Percent(FUN_000b3c68(self)->lift1E4);
            curve *= Percent(FUN_000b3c68(self)->curve1E8);
            voice = 2;
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(FUN_000b3c68(self)->speed1F4);
            lift *= Percent(FUN_000b3c68(self)->lift1F8);
            curve *= Percent(FUN_000b3c68(self)->curve1FC);
            voice = 1;
            break;
        case SHOT_BUTTON_TYPE_LOB:
            speed *= Percent(FUN_000b3c68(self)->speed208);
            lift *= Percent(FUN_000b3c68(self)->lift20C);
            curve *= Percent(FUN_000b3c68(self)->curve210);
            voice = 3;
            break;
        }
        byDistance = false;
        byTiming = false;
        byHeight = false;
        byMove = false;
        byBounce = false;
        float a, b, low, high;
        float off = FUN_000ad6a0(self, &a, &b, &low, &high, shotButtonType, shotType, &from);
        if (off != 0.0f) {
            float speedRate, liftRate;
            if (off > 0.0f) {
                speedRate = Percent(DAT_00341378);
                liftRate = Percent(DAT_0034137c);
            } else {
                speedRate = Percent(DAT_00341384);
                liftRate = Percent(DAT_00341388);
            }
            off = fabsf(off);
            liftRate = Lerp(DAT_002d4728, liftRate, off);
            speed *= Lerp(DAT_002d4724, speedRate, off);
            lift *= liftRate;
            curve *= liftRate;
        }
        break;
    }
    case SHOT_SMASH:
        speed *= Percent(FUN_000b3c68(self)->speed1CC);
        lift *= Percent(FUN_000b3c68(self)->lift1D0);
        curve *= Percent(FUN_000b3c68(self)->curve1D4);
        voice = 3;
        byBounce = false;
        break;
    case SHOT_KIND_3:
        speed *= Percent(FUN_000b3c68(self)->speed174);
        lift *= Percent(FUN_000b3c68(self)->lift178);
        curve *= Percent(FUN_000b3c68(self)->curve17C);
        voice = 0;
        slowSwing = true;
        break;
    case SHOT_KIND_4:
        speed *= Percent(FUN_000b3c68(self)->speed19C);
        lift *= Percent(FUN_000b3c68(self)->lift1A0);
        curve *= Percent(FUN_000b3c68(self)->curve1A4);
        voice = 0;
        break;
    case SHOT_KIND_5:
        speed *= Percent(FUN_000b3c68(self)->speed1B4);
        lift *= Percent(FUN_000b3c68(self)->lift1B8);
        curve *= Percent(FUN_000b3c68(self)->curve1BC);
        voice = 0;
        break;
    case SHOT_KIND_6:
        speed = FUN_000b3c68(self)->speed18C;
        lift = Lerp(DAT_00341244, DAT_00341240, strength);
        curve *= curveAdd + Percent(FUN_000b3c68(self)->curve190);
        voice = 1;
        byTiming = false;
        byMove = false;
        byTired = false;
        break;
    case SHOT_KIND_8:
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(FUN_000b3c68(self)->speed104);
            lift *= Percent(FUN_000b3c68(self)->lift108);
            curve *= Percent(FUN_000b3c68(self)->curve10C);
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(Lerp(FUN_000b3c68(self)->speed104, FUN_000b3c68(self)->speed11C, strength));
            lift *= Percent(Lerp(FUN_000b3c68(self)->lift108, FUN_000b3c68(self)->lift120, strength));
            curve *= Percent(Lerp(FUN_000b3c68(self)->curve10C, FUN_000b3c68(self)->curve124, strength));
            byMove = false;
            break;
        }
        voice = 0;
        byBounce = false;
        break;
    case SHOT_KIND_9: {
        float back = Clamp(fabsf((from.z * self->side.z - NET_LINE) / (SERVICE_LINE - NET_LINE)), DAT_002d46b0, DAT_002d46b4);
        float reach = Lerp(FUN_000b3c68(self)->height144, FUN_000b3c68(self)->height140, back);
        float up = Clamp(from.y / (Percent(reach) * StandHeight(self)), DAT_002d472c, DAT_002d4730);
        switch (shotButtonType) {
        case SHOT_BUTTON_TYPE_FLAT:
            speed *= Percent(Lerp(FUN_000b3c68(self)->speed130, FUN_000b3c68(self)->speed104, up));
            lift *= Percent(Lerp(FUN_000b3c68(self)->lift134, FUN_000b3c68(self)->lift108, up));
            curve *= Percent(Lerp(FUN_000b3c68(self)->curve138, FUN_000b3c68(self)->curve10C, up));
            break;
        case SHOT_BUTTON_TYPE_SLICE:
            speed *= Percent(Lerp(FUN_000b3c68(self)->speed14C, FUN_000b3c68(self)->speed11C, up));
            lift *= Percent(Lerp(FUN_000b3c68(self)->lift150, FUN_000b3c68(self)->lift120, up));
            curve *= Percent(Lerp(FUN_000b3c68(self)->curve154, FUN_000b3c68(self)->curve124, up));
            byMove = false;
            break;
        }
        voice = 0;
        byBounce = false;
        break;
    }
    case SHOT_KIND_10:
        speed *= Percent(FUN_000b3c68(self)->speed160);
        lift *= Percent(FUN_000b3c68(self)->lift164);
        curve *= Percent(FUN_000b3c68(self)->curve168);
        voice = 0;
        byBounce = false;
        break;
    case SHOT_SPECIAL:
        speed *= Percent(RandomBetween(FUN_000b3c68(self)->speedMinAC, FUN_000b3c68(self)->speedMaxB0));
        lift *= Percent(RandomBetween(FUN_000b3c68(self)->liftMinB4, FUN_000b3c68(self)->liftMaxB8));
        voice = 0;
        byHeight = false;
        curve = 0.0f;
        break;
    case SHOT_KIND_7:
        speed *= Percent(FUN_000b3c68(self)->speed9C);
        lift *= Percent(FUN_000b3c68(self)->liftA0);
        voice = 0;
        curve = 0.0f;
        break;
    case SHOT_NET: {
        speed *= Percent(RandomBetween(FUN_000b3c68(self)->speedMinAC, FUN_000b3c68(self)->speedMaxB0));
        Vec4 way = WayTo(from, to);
        if (way.x == 0.0f && way.y == 0.0f && way.z == 0.0f)
            way.z = 1.0f;
        speed *= FlatLength(way) / Length(way);
        lift *= Percent(RandomBetween(FUN_000b3c68(self)->liftMinB4, FUN_000b3c68(self)->liftMaxB8));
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
            float rate = Percent(FUN_000b3c68(self)->highBackLift);
            speed *= Percent(FUN_000b3c68(self)->highBackSpeed);
            lift *= rate;
            curve *= -rate;
            break;
        }
        default: {
            float rate = Percent(FUN_000b3c68(self)->backLift);
            if (byTiming) {
                speed *= Percent(FUN_000b3c68(self)->backSpeed);
                lift *= rate;
            }
            curve *= -rate;
            break;
        }
        }
    }
    if (byTired) {
        float rate = Percent(DAT_003411f0[self->m_TiredLevel]);
        speed *= rate;
        lift *= rate;
        curve *= rate;
    }
    if (byMove && self->slide != 0 && self->slide != 1) {
        float angle = self->m_LastMoveAngle;
        float rate = 0.0f;
        if (fabsf(angle) < ANGLE_60) {
            rate = Percent(DAT_003411b8);
        } else {
            angle = WrapAngle(angle - PI);
            if (fabsf(angle) < ANGLE_60)
                rate = Percent(DAT_003411bc);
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
            speedRate = Percent(DAT_00341354);
            liftRate = Percent(DAT_00341358);
        } else if (ball->speed.y >= 0.0f) {
            speedRate = Percent(DAT_00341360);
            liftRate = Percent(DAT_00341364);
        }
        speed *= speedRate;
        lift *= liftRate;
        curve *= liftRate;
    }
    if (byTiming && shotTiming != 0 && DAT_00341284 >= shotTiming && shotTiming >= DAT_00341288) {
        float t, speedRate, liftRate;
        if (shotTiming > 0) {
            t = (float)shotTiming / (float)DAT_00341284;
            speedRate = Percent(FUN_000b3c68(self)->earlySpeed);
            liftRate = Percent(FUN_000b3c68(self)->earlyLift);
        } else {
            t = (float)shotTiming / (float)DAT_00341288;
            speedRate = Percent(FUN_000b3c68(self)->lateSpeed);
            liftRate = Percent(FUN_000b3c68(self)->lateLift);
        }
        speed *= Lerp(DAT_002d4734, speedRate, t);
        lift *= Lerp(DAT_002d4738, liftRate, t);
        curve *= Lerp(DAT_002d473c, liftRate, t);
    }
    if (byHeight) {
        float over = from.y;
        float base = Percent(DAT_003411fc) * StandHeight(self);
        over -= base;
        int row = HeightRowOf(self, shotButtonType, shotType);
        float speedBase = Percent(DAT_00341410[row].base);
        float liftBase = Percent(DAT_00341410[row].baseLift);
        float speedLow = Percent(DAT_00341410[row].lowSpeed);
        float liftLow = Percent(DAT_00341410[row].lowLift);
        float speedHigh = Percent(DAT_00341410[row].highSpeed);
        float liftHigh = Percent(DAT_00341410[row].highLift);
        float speedRate, liftRate;
        if (over > 0.0f) {
            float t = Clamp(over / -base, DAT_002d4740, DAT_002d4744);
            speedRate = Lerp(speedBase, speedLow, t);
            liftRate = Lerp(liftBase, liftLow, t);
        } else {
            float t = Clamp(over / (-Percent(FUN_000b3c68(self)->jumpReach) - base), DAT_002d4748, DAT_002d474c);
            speedRate = Lerp(speedBase, speedHigh, t);
            liftRate = Lerp(liftBase, liftHigh, t);
        }
        speed *= speedRate;
        lift *= liftRate;
        curve *= liftRate;
    }
    float aimSide, aimLength;
    FUN_000adb10(self, &aimSide, &aimLength, input);
    if (aimSide == 0.0f && ABS(shotTiming) <= 0 && shotType != SHOT_SERVE && shotButtonType == SHOT_BUTTON_TYPE_FLAT) {
        float rate = Lerp(DAT_002d4754, Percent(DAT_003411b4), Min(DAT_002d4750, fabsf(from.x) / HALF_WIDTH));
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
                float a = Percent(DAT_003414a8);
                float b = Percent(DAT_003414b0);
                speed *= a;
                lift *= b;
            } else {
                float a = Percent(DAT_003414a4);
                float b = Percent(DAT_003414ac);
                speed *= a;
                lift *= b;
            }
            break;
        case SHOT_STROKE:
            switch (shotButtonType) {
            case SHOT_BUTTON_TYPE_SLICE:
                plain = false;
                if (HasSkill(self, SKILL_SMASH)) {
                    float a = Percent(DAT_00341490);
                    float b = Percent(DAT_00341498);
                    speed *= a;
                    lift *= b;
                } else {
                    float a = Percent(DAT_0034148c);
                    float b = Percent(DAT_00341494);
                    speed *= a;
                    lift *= b;
                }
                break;
            case SHOT_BUTTON_TYPE_LOB:
                plain = false;
                if (HasSkill(self, SKILL_SMASH)) {
                    float a = Percent(DAT_003414c8);
                    float b = Percent(DAT_003414d0);
                    speed *= a;
                    lift *= b;
                } else {
                    float a = Percent(DAT_003414c4);
                    float b = Percent(DAT_003414cc);
                    speed *= a;
                    lift *= b;
                }
                break;
            }
            break;
        }
        if (plain) {
            if (HasSkill(self, SKILL_SMASH)) {
                float a = Percent(DAT_00341218);
                float b = Percent(DAT_0034121c);
                speed *= a;
                lift *= b;
            } else {
                float a = Percent(DAT_00341210);
                float b = Percent(DAT_00341214);
                speed *= a;
                lift *= b;
            }
        }
        voice = 5;
    }
    if (self->running) {
        float t = (float)self->runFrames / DAT_00341314;
        float liftRate = Lerp(DAT_002d475c, Percent(DAT_0034130c), t);
        speed *= Lerp(DAT_002d4758, Percent(DAT_00341308), t);
        lift *= liftRate;
        curve *= liftRate;
    }
    if (shotType != SHOT_SMASH && shotType != SHOT_NET && shotType != SHOT_SPECIAL)
        speed = Clamp(speed, Percent(fullSpeed * DAT_003414fc), Percent(fullSpeed * DAT_00341500));

    float limit = SpeedLimit(shotButtonType, shotType, from, to, speed, lift);
    float ballSpeed = speed < limit ? limit : speed;

    if (byDistance) {
        float distance = FlatLength(WayTo(from, to));
        float full, speedRate, liftRate;
        if (shotType == SHOT_STROKE && shotButtonType == SHOT_BUTTON_TYPE_LOB) {
            full = Percent(DAT_00341128);
            speedRate = DAT_0034114c;
            liftRate = DAT_00341150;
        } else if (shotType == SHOT_STROKE && shotButtonType == SHOT_BUTTON_TYPE_SLICE) {
            full = Percent(DAT_00341134);
            speedRate = DAT_00341144;
            liftRate = DAT_00341148;
        } else if (shotType == SHOT_KIND_6) {
            full = Percent(DAT_00341138);
            speedRate = DAT_00341154;
            liftRate = DAT_00341158;
        } else if (shotType == SHOT_KIND_8) {
            full = Percent(DAT_0034112c);
            speedRate = DAT_0034115c;
            liftRate = DAT_00341160;
        } else if (shotType == SHOT_KIND_10) {
            full = Percent(DAT_0034112c);
            speedRate = DAT_00341164;
            liftRate = DAT_00341168;
        } else if (shotType == SHOT_SMASH) {
            full = Percent(DAT_00341130);
            speedRate = DAT_0034116c;
            liftRate = DAT_00341170;
            distance = FlatLength(from);
        } else {
            full = Percent(DAT_00341124);
            speedRate = DAT_0034113c;
            liftRate = DAT_00341140;
        }
        speedRate = 1.0f - speedRate + speedRate * distance / full;
        float rate = 1.0f - liftRate + liftRate * distance / full;
        ballSpeed *= speedRate;
        lift *= rate;
        curve *= rate;
    }
    if (slowSwing && !special && ballSpeed / fullSpeed < 0.5f) {
        int motion = self->model->Motion(0);
        int next = self->model->Motion(1);
        if (FUN_000b1404(self, &motion, &next)) {
            bool turned[BLEND_COUNT];
            float at[BLEND_COUNT];
            float rate[BLEND_COUNT];
            for (int i = 0; i < BLEND_COUNT; i++) {
                turned[i] = self->model->Turned(i);
                at[i] = self->model->At(i);
                rate[i] = self->model->Rate(i);
            }
            FUN_000b237c(self, motion, turned[0], at[0], next, turned[1], at[1], false, 0, 0, 0.0f);
            FUN_000937a0(self->model, 0, rate[0]);
            FUN_000937a0(self->model, 1, rate[1]);
            FUN_00093654(self->model);
        }
    }
    if (shotType == SHOT_KIND_6) {
        float come = FlatLength(ball->Speed()) / FRAME_RATE;
        float share = Percent(DAT_00341374);
        float longer = share * (come - ballSpeed * (1.0f / 108.0f)) * Percent(100.0f - power / 2.0f);
        longer = Clamp(longer, DAT_002d4760, Percent(DAT_00341370));
        to.z += longer * self->side.z;
    }
    if (special)
        shotType = SHOT_SPECIAL;
    bool slide = IsSlide(shotType, self->slide);
    bool deep = self->pos.z >= SERVICE_LINE;
    ShotRecord shot;
    shot.Set(ball->point, from, to, self->team, self->slot, shotButtonType, shotType, shotTiming, self->front, self->smash,
             slide, deep, ballSpeed, lift, curve, self->random, voice, DAT_00338b44->unkac);
    FUN_000b0d40(self, &shot, true, 0);
    FUN_00096588(self, &shot);
}
