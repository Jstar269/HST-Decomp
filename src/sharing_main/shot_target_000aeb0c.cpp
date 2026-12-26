/* HSTMATCH module=hstp_trans_main.prx start=0x000aeb0c end=0x000afdf8 symbol=FUN_000aeb0c lang=c++ data=0x0037accc */
/* Reconstruction by an AI agent: port of shot_target_000ac0f8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* How far a shot misses the place it is aimed at: the sideways aim of the player, then a random error to the side and
   along the way of the ball ("bure") that depends on the kind of shot, the height of the ball, the run-up and the
   ground. The names limitShot, limitSnatch, bureMinus and burePlus are those of the Sharing module's assertions. */
#pragma inline_depth(8)
#include "hst/ball.h"
#include "hst/scene.h"
#include "hst/stat_calc.h"

#define CENTI 0.01f
#define RANDOM_MASK 0xfffff800
#define RANDOM_UNIT (1.0f / 2147483648.0f)
#define MARGIN 0.099999994f                 /* metres inside the line that are aimed at */
#define SINGLES_HALF_WIDTH (4.5f * 0.9144f)
#define DOUBLES_HALF_WIDTH (6.0f * 0.9144f)
#define SERVICE_LINE (7.0f * 0.9144f)
#define BASE_LINE (13.0f * 0.9144f - 0.1f)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator*(const Vec4 &o) const;
    Vec4 Times(const Vec4 &o) const;
    Vec4 operator*(float s) const;
    Vec4 operator-(const Vec4 &o) const;
    Vec4 &operator+=(const Vec4 &o);
    void Normalize();
} __attribute__((aligned(16)));

struct Player {
    char pad000[0x150];
    int hand;               /* 0x150 */
    StatMod *mod;           /* 0x154 */
    char pad158[0x41c - 0x158];
    int runFrames;          /* 0x41c */
    char pad420[0x440 - 0x420];
    int level;              /* 0x440 */
    char pad444[0x44c - 0x444];
    int slideFrames;        /* 0x44c */
    char pad450[0x4b0 - 0x450];
    float sideAim;          /* 0x4b0 the parts of the last shot, kept for display */
    float lengthAim;        /* 0x4b4 */
    float sideError;        /* 0x4b8 */
    float bureMinus;       /* 0x4bc */
    float burePlus;        /* 0x4c0 */
    char pad4c4[0x580 - 0x4c4];
    Vec4 pos;               /* 0x580 */
    char pad590[0x5a0 - 0x590];
    Vec4 side;              /* 0x5a0 */
    float SideDistance(const Vec4 &place, bool front) const;
    Vec4 ToSide(const Vec4 &place) const { return place * side; }
};

struct Rule {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    char pad46[0x61 - 0x46];
    unsigned char unk61;    /* 0x61 */
};

extern "C" {
extern const char DAT_0037a6cc[];   /* format of the assertion message */
extern const char DAT_0037a704[];   /* "Player.cpp" */
extern const char DAT_0037a8b8[];   /* "false" */
void FUN_00097e3c(const char *, ...);
extern Scene *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern const float DAT_0037acac;    /* 0.0 */
extern const float DAT_0037acb0;    /* 0.0 */
/* tuning values, most of them in percent */
extern unsigned char DAT_003ea645;
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern float DAT_003ea4d0;
extern float DAT_003ea4dc;
extern float DAT_003ea4e0;
extern float DAT_003ea4e4;
extern float DAT_003ea4e8;
extern float DAT_003ea4ec;
extern float DAT_003ea4f0;
extern float DAT_003ea500;
extern float DAT_003ea504;
extern float DAT_003ea53c;
extern float DAT_003ea654;
extern float DAT_003ea6f0;
extern float DAT_003ea6f4;
extern float DAT_003ea6f8;
extern float DAT_003ea6fc;
extern float DAT_003ea700;
extern float DAT_003ea704;
extern float DAT_003ea708;
extern float DAT_003ea70c;
extern float DAT_003ea710;
extern float DAT_003ea714;
extern float DAT_003ea720;
extern float DAT_003ea724;
extern float DAT_003ea728;
extern float DAT_003ea72c;
extern float DAT_003ea730;
extern float DAT_003ea734;
extern float DAT_003ea738;
extern float DAT_003ea73c;
extern float DAT_003ea740;
extern float DAT_003ea744;
extern float DAT_003ea748;
extern float DAT_003ea74c;
extern float DAT_003ea7b0;
extern float DAT_003ea7b4;
extern float DAT_003ea7b8;
extern float DAT_003ea7bc;
extern float DAT_003ea7c0;
extern float DAT_003ea7c4;
extern float DAT_003ea7c8;
extern float DAT_003ea838;
Vec4 FUN_000afdf8(Player *, const Vec4 &, float, float);
int FUN_000b01ac(Player *, const Vec4 &);
float FUN_000b072c(float, Player *, int);
float FUN_000b0d78(Player *, int, int, bool, bool, int);
float FUN_000b1358(Player *, float);
StatRec *FUN_000b6e80(Player *);
int FUN_000b44f8(Player *, int, int);
float FUN_00170a30(StatRec *, int, StatMod *);
unsigned FUN_0001342c();
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00022540(Vec4 *, const Vec4 *);
float fabsf(float);
}

inline Vec4 Vec4::Times(const Vec4 &o) const { Vec4 r; FUN_00022478(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(const Vec4 &o) const { return Times(o); }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_0002245c(&r, this, &o); return r; }
inline Vec4 &Vec4::operator+=(const Vec4 &o) { FUN_00022440(this, this, &o); return *this; }
inline void Vec4::Normalize() { FUN_00022540(this, this); }

inline float Percent(const float &v) { return CENTI * v; }
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
inline const float &Min(const float &a, const float &b) { return b < a ? b : a; }
inline float Clamp(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (!(v > hi) ? v : hi); }
inline float Limit(const float &v, const float &hi) { return !(v > hi) ? v : hi; }
inline float Lerp(const float &a, const float &b, float t) { return a + t * (b - a); }
inline const int &SideRange(int direction) { return direction > 0 ? DAT_003ea5c4 : DAT_003ea5c8; }
inline float Random() { return RANDOM_UNIT * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

/* How far a place is to the side of the body, 0 when it is on the other side. */
inline float Player::SideDistance(const Vec4 &place, bool front) const
{
    Vec4 away = place - pos;
    if (front == (hand == 0))
        away.x = Max(DAT_0037acac, away.x);
    else
        away.x = Min(DAT_0037acb0, away.x);
    return away.x;
}

inline bool IsInReach(float y, float lim)
{
    if (y > lim && y < 0.0f)
        return true;
    return false;
}

inline bool IsLow(Player *self, const Vec4 &point)
{
    return IsInReach(point.y, CENTI * DAT_003ea53c * -(CENTI * FUN_000b6e80(self)->standReach));
}

extern "C" Vec4 FUN_000aeb0c(Player *self, const Vec4 &point, Vec4 aim, float sidePush, float lengthPush, int strength,
                             int kind, int direction, bool front, bool special, int ground, bool random, bool record, bool exact)
{

    if (record) {
        self->sideAim = 0.0f;
        self->lengthAim = 0.0f;
        self->sideError = 0.0f;
        self->bureMinus = 0.0f;
        self->burePlus = 0.0f;
    }
    if (self->mod->id / 10 == 50)
        random = false;
    Vec4 result(0.0f, 0.0f, 0.0f, 0.0f);
    if (direction != 0) {
        float side = direction;
        if (front == (self->hand == 0))
            side = -side;
        float reach = 0.0f;
        if (DAT_003ea645) {
            reach = ABS(SideRange(direction));
            Vec4 widest = FUN_000afdf8(self, point, side < 0.0f ? -1.0f : 1.0f, 0.0f).Times(self->side);
            float limit = (DAT_003e1e84->singles ? SINGLES_HALF_WIDTH : DOUBLES_HALF_WIDTH) - MARGIN;
            if (side < 0.0f)
                limit = -limit;
            reach = side * fabsf(limit - widest.x) / reach;
        } else {
            switch (FUN_000b01ac(self, point)) {
            default:
                ASSERT(false, DAT_0037a8b8, 9532)
            case 0: reach = Percent(DAT_003ea4d0); break;
            case 1: reach = Percent(DAT_003ea500); break;
            case 2: reach = Percent(DAT_003ea504); break;
            }
            reach *= side;
        }
        if (0.0f == sidePush || sidePush * reach < 0.0f) {
            switch (kind) {
            case 2:
            case 8:
            case 9:
            case 10:
                reach *= Percent(DAT_003ea4ec);
                break;
            }
        }
        if (record)
            self->sideAim = reach;
        result.x += reach * self->side.x;
    }
    result.x = FUN_000b072c(aim.x + result.x, self, ground) - aim.x;
    Ball *ball = DAT_003e19f0->ball;
    float spread = FUN_000b1358(self, FUN_000b0d78(self, strength, kind, special, front, ground));
    float snatch = 1.0f;
    if (kind == 11) {
        float limitShot = CENTI * FUN_000b6e80(self)->sideReach;
        float limitSnatch = 0.5f + CENTI * FUN_00170a30(FUN_000b6e80(self), 0, self->mod);
        ASSERT(limitShot < limitSnatch, "limitShot < limitSnatch", 9587)
        float away = self->SideDistance(self->ToSide(point), front);
        snatch = Lerp(1.0f, Percent(DAT_003ea838), Clamp((away - limitShot) / (limitSnatch - limitShot), 0.0f, 1.0f));
    }
    if (random) {
        float error;
        if (kind == 11) {
            error = Percent(DAT_003ea4e8);
            error *= snatch;
        } else if (ground == 3) {
            error = Lerp(Percent(DAT_003ea4dc), Percent(DAT_003ea4e0), Clamp(self->slideFrames / DAT_003ea4e4, 0.0f, 1.0f));
        } else if (ground == 4) {
            error = Percent(DAT_003ea74c);
        } else {
            float run = self->runFrames / DAT_003ea654;
            if (run >= 1.0f)
                error = Percent(DAT_003ea744);
            else if (run >= 0.5f)
                error = Percent(DAT_003ea748);
            else
                error = Percent(DAT_003ea4dc);
        }
        switch (kind) {
        case 2:
        case 8:
        case 9:
        case 10:
            error *= Percent(DAT_003ea4f0);
            break;
        }
        if (IsLow(self, point))
            error *= Percent(DAT_003ea720);
        if (!front)
            error *= Percent(DAT_003ea724);
        if (FUN_000b44f8(self, strength, kind) < 0)
            error *= Percent(DAT_003ea728);
        if (ball->unk1d4 == 0) {
            switch (kind) {
            case 2:
            case 8:
            case 9:
            case 10:
                break;
            case 0:
                if (self->pos.z >= -SERVICE_LINE && (strength == 1 || strength == 2))
                    break;
            default:
                error *= Percent(DAT_003ea72c);
                break;
            }
        }
        if ((!special && kind != 2) || strength == 1) {
            if (kind != 11) {
                if (strength == 1)
                    error *= Percent(DAT_003ea734);
                else
                    error *= Percent(DAT_003ea730);
            }
        }
        if (special && !DAT_003e1e84->unk61 && (ball->unk240 || ball->unk23c == 2 || (ball->unk23c == 1 && ball->unk238 == 2)))
            error *= Percent(DAT_003ea740);
        if (self->level >= 2)
            error *= Percent(DAT_003ea73c);
        else if (self->level > 0)
            error *= Percent(DAT_003ea738);
        error *= spread;
        if (record)
            self->sideError = error;
        float amount = Random();
        if (Random() < 0.5f)
            amount = -amount;
        float shift = error * amount;
        if (!exact)
            result.x += shift * self->side.x;
    }
    aim.x = aim.x + result.x;
    if (random) {
        float bureMinus = 0.0f;
        bureMinus += Percent(DAT_003ea6f0);
        if (IsLow(self, point) && kind != 11)
            bureMinus += Percent(DAT_003ea6f4);
        if (ball->unk1d4 == 1 && ball->vel.y < 0.0f)
            bureMinus += Percent(DAT_003ea6f8);
        if (kind == 11) {
            float extra = Percent(DAT_003ea6fc);
            bureMinus += extra * snatch;
        }
        if (kind == 7)
            bureMinus += Percent(DAT_003ea700);
        float burePlus = 0.0f;
        if (ball->unk1d4 == 0) {
            switch (kind) {
            case 2:
            case 8:
            case 9:
            case 10:
                break;
            case 0:
                if (self->pos.z >= -SERVICE_LINE && (strength == 1 || strength == 2))
                    break;
            default:
                burePlus += Percent(DAT_003ea704);
                break;
            }
        }
        if (ground == 3)
            burePlus += Lerp(0.0f, Percent(DAT_003ea708), Clamp(self->slideFrames / DAT_003ea4e4, 0.0f, 1.0f));
        if (ground == 4)
            burePlus += Percent(DAT_003ea70c);
        if (kind == 11) {
            float extra = Percent(DAT_003ea710);
            burePlus += extra * snatch;
        }
        if (kind == 7)
            burePlus += Percent(DAT_003ea714);
        switch (kind) {
        case 0:
            switch (strength) {
            case 1:
                bureMinus *= Percent(DAT_003ea7b0);
                burePlus *= Percent(DAT_003ea7b4);
                break;
            case 2:
                bureMinus *= Percent(DAT_003ea7c0);
                burePlus *= Percent(DAT_003ea7c4);
                break;
            }
            break;
        case 6:
            bureMinus *= Percent(DAT_003ea7b8);
            break;
        case 3:
            bureMinus *= Percent(DAT_003ea7c8);
            break;
        case 8:
        case 9:
        case 10:
            switch (strength) {
            case 1:
                burePlus *= Percent(DAT_003ea7bc);
                break;
            }
            break;
        }
        bureMinus *= spread;
        burePlus *= spread;
        if (record) {
            self->bureMinus = -bureMinus;
            self->burePlus = burePlus;
        }
        ASSERT(bureMinus >= 0.0f, "bureMinus >= 0.0f", 9880)
        ASSERT(burePlus >= 0.0f, "burePlus >= 0.0f", 9881)
        float total = bureMinus + burePlus;
        if (total > 0.0f) {
            float range = burePlus;
            if (Random() < bureMinus / total)
                range = -bureMinus;
            range *= Random();
            Vec4 way = aim - point;
            Vec4 flat(way.x, 0.0f, way.z, 0.0f);
            flat.Normalize();
            flat.w = 0.0f;
            if (!exact)
                result += flat * range;
        }
        if (lengthPush > 0.0f && kind == 0 && strength == 2) {
            float run = Limit(self->runFrames / DAT_003ea654, 1.0f);
            float low = CENTI * DAT_003ea53c * -(CENTI * FUN_000b6e80(self)->standReach);
            float high = -Percent(FUN_000b6e80(self)->standReach);
            switch (kind) {
            case 2:
            case 4:
            case 10:
                low = -Percent(FUN_000b6e80(self)->standReach);
                high = -Percent(FUN_000b6e80(self)->jumpReach);
                break;
            case 8:
                high = -Percent(FUN_000b6e80(self)->jumpReach);
                break;
            }
            ASSERT(low != high, "low != high", 9930)
            float height = Clamp((point.y - low) / (high - low), 0.0f, 1.0f);
            float sum = run + height;
            sum *= 0.75f;
            sum = Clamp(sum, 0.0f, 1.0f);
            float length = sum * (BASE_LINE * self->side.z - aim.z);
            if (record)
                self->lengthAim = length * self->side.z;
            result.z += length;
        }
    }
    return result;
}
