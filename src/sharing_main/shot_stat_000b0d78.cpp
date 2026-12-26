/* HSTMATCH module=hstp_trans_main.prx start=0x000b0d78 end=0x000b1358 symbol=FUN_000b0d78 lang=c++ rodata=0x002cff24 */
/* Reconstruction by an AI agent: port of shot_stat_000ae050.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Power of a shot: the percentage of the character's record for the shot kind and strength, changed by the state of the
   ball, the height at which it is hit, the run-up and the ground, then handed to the stat calculation. */
#include "hst/ball.h"
#include "hst/scene.h"
#include "hst/stat_calc.h"

struct Vec4 {
    float x, y, z, w;
    Vec4(const BallVec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct ShotPlayer {
    char pad000[0x148];
    int slot;               /* 0x148 */
    char pad14c[0x154 - 0x14c];
    StatMod *mod;           /* 0x154 */
    char pad158[0x41c - 0x158];
    int runFrames;          /* 0x41c */
    char pad420[0x4e0 - 0x420];
    unsigned char running;  /* 0x4e0 */
};

struct PlayerSlot {
    char pad00[0x7f];
    unsigned char team;     /* 0x7f */
    char pad80[0x120 - 0x80];
};

extern "C" {
extern Scene *DAT_003e19f0;
extern void *DAT_003e1e84;
extern int DAT_003f3aac;
extern PlayerSlot DAT_003eaaf0[];
/* tuning values in percent */
extern float DAT_003ea650;
extern float DAT_003ea654;
extern float DAT_003ea69c;
extern float DAT_003ea6a8;
extern float DAT_003ea6c0;
extern float DAT_003ea6cc;
extern float DAT_003ea718;
extern float DAT_003ea71c;
extern float DAT_003ea7fc;
extern float DAT_003ea800;
extern const float DAT_0037ade0;    /* 1.0 */
extern const float DAT_0037ade4;    /* 1.0 */

StatRec *FUN_000b6e80(ShotPlayer *);
int FUN_000dfc74(void *, int);
bool FUN_0025e0c0(int, int, int);
float FUN_000b01d8(ShotPlayer *, float *, float *, float *, float *, int, int, Vec4 *);
float FUN_0017020c(StatRec *, StatMod *, int, float, bool);
float fabsf(float);
extern const char DAT_0037a6cc[];   /* assertion "%s" failed: file "%s", line %d */
extern const char DAT_0037a8b8[];   /* false */
extern const char DAT_0037a704[];   /* Player.cpp */
void FUN_00097e3c(const char *, ...);
}

inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
/* the debug build stops on a kind or strength without a value */
#define PLAYER_FAIL(line) do { FUN_00097e3c(DAT_0037a6cc, DAT_0037a8b8, DAT_0037a704, line); for (;;) {} } while (0)

inline float Percent(float v) { return 0.01f * v; }

inline bool HasSkill(ShotPlayer *self, int skill)
{
    if (FUN_000dfc74(DAT_003e1e84, 17) || FUN_000dfc74(DAT_003e1e84, 18) || FUN_000dfc74(DAT_003e1e84, 19))
        return true;
    return FUN_0025e0c0(DAT_003f3aac, skill, DAT_003eaaf0[self->slot].team);
}

extern "C" float FUN_000b0d78(ShotPlayer *self, int strength, int kind, int special, int skipScale, int ground)
{
    float percent = 100.0f;
    bool altScale = false;
    bool useBall = true;
    switch (kind) {
    case 0:
        switch (strength) {
        case 0: percent = FUN_000b6e80(self)->powerDC; break;
        case 1: percent = FUN_000b6e80(self)->powerEC; break;
        case 2: percent = FUN_000b6e80(self)->powerFC; break;
        default: PLAYER_FAIL(10349);
        }
        break;
    case 1:
        switch (strength) {
        case 0: percent = FUN_000b6e80(self)->power1EC; break;
        case 1: percent = FUN_000b6e80(self)->power200; break;
        case 2: percent = FUN_000b6e80(self)->power214; break;
        default: PLAYER_FAIL(10367);
        }
        useBall = false;
        break;
    case 2:
        percent = FUN_000b6e80(self)->power1D8;
        useBall = false;
        break;
    case 3: percent = FUN_000b6e80(self)->power180; break;
    case 4: percent = FUN_000b6e80(self)->power1A8; break;
    case 5: percent = FUN_000b6e80(self)->power1C0; break;
    case 6:
        percent = FUN_000b6e80(self)->power194;
        if (special) {
            if (HasSkill(self, 14))
                percent *= Percent(DAT_003ea800);
            else
                percent *= Percent(DAT_003ea7fc);
        }
        break;
    case 7: percent = FUN_000b6e80(self)->powerA4; break;
    case 8:
        switch (strength) {
        case 0: percent = FUN_000b6e80(self)->power110; break;
        case 1: percent = FUN_000b6e80(self)->power128; break;
        default: PLAYER_FAIL(10414);
        }
        altScale = true;
        useBall = false;
        break;
    case 9:
        switch (strength) {
        case 0: percent = FUN_000b6e80(self)->power13C; break;
        case 1: percent = FUN_000b6e80(self)->power158; break;
        default: PLAYER_FAIL(10431);
        }
        altScale = true;
        useBall = false;
        break;
    case 10:
        percent = FUN_000b6e80(self)->power16C;
        altScale = true;
        useBall = false;
        break;
    case 11:
    case 12:
        percent = FUN_000b6e80(self)->powerBC;
        break;
    default:
        PLAYER_FAIL(10447);
    }
    Ball *ball = DAT_003e19f0->ball;
    if (useBall) {
        float scale = 1.0f;
        if (ball->unk1d4 == 0)
            scale = Percent(DAT_003ea69c);
        else if (ball->vel.y >= 0.0f)
            scale = Percent(DAT_003ea6a8);
        percent *= scale;
    }
    if (kind == 1) {
        Vec4 pos(ball->pos);
        float a, b, lo, hi;
        float r = FUN_000b01d8(self, &a, &b, &lo, &hi, strength, kind, &pos);
        if (r != 0.0f) {
            float k = r > 0.0f ? Percent(DAT_003ea6c0) : Percent(DAT_003ea6cc);
            percent *= Lerp(DAT_0037ade0, k, fabsf(r));
        }
    }
    if (self->running)
        percent *= DAT_0037ade4 + self->runFrames / DAT_003ea654 * (Percent(DAT_003ea650) - DAT_0037ade4);
    switch (ground) {
    case 3: percent *= Percent(DAT_003ea718); break;
    case 4: percent *= Percent(DAT_003ea71c); break;
    }
    return FUN_0017020c(FUN_000b6e80(self), self->mod, skipScale, percent, altScale);
}
