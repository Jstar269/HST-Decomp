/* HSTMATCH module=EBOOT.BIN start=0x000ae050 end=0x000ae574 symbol=FUN_000ae050 lang=c++ rodata=0x002bff38 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Scene *DAT_003386b0;
extern void *DAT_00338b44;
extern int DAT_0034a77c;
extern PlayerSlot DAT_003417b8[];
/* tuning values in percent */
extern float DAT_00341310;
extern float DAT_00341314;
extern float DAT_0034135c;
extern float DAT_00341368;
extern float DAT_00341380;
extern float DAT_0034138c;
extern float DAT_003413d8;
extern float DAT_003413dc;
extern float DAT_003414bc;
extern float DAT_003414c0;
extern const float DAT_002d471c;    /* 1.0 */
extern const float DAT_002d4720;    /* 1.0 */

StatRec *FUN_000b3c68(ShotPlayer *);
int FUN_000dbc54(void *, int);
bool FUN_0024de88(int, int, int);
float FUN_000ad6a0(ShotPlayer *, float *, float *, float *, float *, int, int, Vec4 *);
float FUN_00163bec(StatRec *, StatMod *, int, float, bool);
float fabsf(float);
}

inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
inline float Percent(float v) { return 0.01f * v; }

inline bool HasSkill(ShotPlayer *self, int skill)
{
    if (FUN_000dbc54(DAT_00338b44, 17) || FUN_000dbc54(DAT_00338b44, 18) || FUN_000dbc54(DAT_00338b44, 19))
        return true;
    return FUN_0024de88(DAT_0034a77c, skill, DAT_003417b8[self->slot].team);
}

extern "C" float FUN_000ae050(ShotPlayer *self, int strength, int kind, int special, int skipScale, int ground)
{
    float percent = 100.0f;
    bool altScale = false;
    bool useBall = true;
    switch (kind) {
    case 0:
        switch (strength) {
        case 0: percent = FUN_000b3c68(self)->powerDC; break;
        case 1: percent = FUN_000b3c68(self)->powerEC; break;
        case 2: percent = FUN_000b3c68(self)->powerFC; break;
        }
        break;
    case 1:
        switch (strength) {
        case 0: percent = FUN_000b3c68(self)->power1EC; break;
        case 1: percent = FUN_000b3c68(self)->power200; break;
        case 2: percent = FUN_000b3c68(self)->power214; break;
        }
        useBall = false;
        break;
    case 2:
        percent = FUN_000b3c68(self)->power1D8;
        useBall = false;
        break;
    case 3: percent = FUN_000b3c68(self)->power180; break;
    case 4: percent = FUN_000b3c68(self)->power1A8; break;
    case 5: percent = FUN_000b3c68(self)->power1C0; break;
    case 6:
        percent = FUN_000b3c68(self)->power194;
        if (special) {
            if (HasSkill(self, 14))
                percent *= Percent(DAT_003414c0);
            else
                percent *= Percent(DAT_003414bc);
        }
        break;
    case 7: percent = FUN_000b3c68(self)->powerA4; break;
    case 8:
        switch (strength) {
        case 0: percent = FUN_000b3c68(self)->power110; break;
        case 1: percent = FUN_000b3c68(self)->power128; break;
        }
        altScale = true;
        useBall = false;
        break;
    case 9:
        switch (strength) {
        case 0: percent = FUN_000b3c68(self)->power13C; break;
        case 1: percent = FUN_000b3c68(self)->power158; break;
        }
        altScale = true;
        useBall = false;
        break;
    case 10:
        percent = FUN_000b3c68(self)->power16C;
        altScale = true;
        useBall = false;
        break;
    case 11:
    case 12:
        percent = FUN_000b3c68(self)->powerBC;
        break;
    }
    Ball *ball = DAT_003386b0->ball;
    if (useBall) {
        float scale = 1.0f;
        if (ball->unk1d4 == 0)
            scale = Percent(DAT_0034135c);
        else if (ball->vel.y >= 0.0f)
            scale = Percent(DAT_00341368);
        percent *= scale;
    }
    if (kind == 1) {
        Vec4 pos(ball->pos);
        float a, b, lo, hi;
        float r = FUN_000ad6a0(self, &a, &b, &lo, &hi, strength, kind, &pos);
        if (r != 0.0f) {
            float k = r > 0.0f ? Percent(DAT_00341380) : Percent(DAT_0034138c);
            percent *= Lerp(DAT_002d471c, k, fabsf(r));
        }
    }
    if (self->running)
        percent *= DAT_002d4720 + self->runFrames / DAT_00341314 * (Percent(DAT_00341310) - DAT_002d4720);
    switch (ground) {
    case 3: percent *= Percent(DAT_003413d8); break;
    case 4: percent *= Percent(DAT_003413dc); break;
    }
    return FUN_00163bec(FUN_000b3c68(self), self->mod, skipScale, percent, altScale);
}
