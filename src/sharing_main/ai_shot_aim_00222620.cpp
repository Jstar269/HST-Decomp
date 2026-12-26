/* HSTMATCH module=hstp_trans_main.prx start=0x00222620 end=0x00222994 symbol=FUN_00222620 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_aim_00213804.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `land` points at the returned temporary itself (a named copy or a const reference builds the arguments of the next call in the other order). */
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

struct Input {
    char pad00[0xa0];
    Vec4 stick;               /* 0xa0 direction of the pad, -1 to 1 */
};

struct Player {
    char pad000[0x5a0];
    Vec4 axis;                /* 0x5a0 */
};

struct Rule;

extern "C" {
extern Rule *DAT_003e1e84;
unsigned FUN_0001342c(void);            /* rand */
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 FUN_000aea60(Player *, Input *, int shot, float *power, float *angle);
int FUN_000e1f50(Rule *, const Vec4 *, int serve);
float fabsf(float);
}

static inline Vec4 operator*(const Vec4 &v, const Vec4 &q)
{
    Vec4 r;
    FUN_00022478(&r, &v, &q);
    return r;
}

static inline float Rand01() { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }

/* Chooses the stick direction of the opponent's shot: the one that lands nearest to `target`, or a random one
   when there is no target. Returns where the shot lands. */
extern "C" Vec4 FUN_00222620(Player *self, Input *input, int shot, const Vec4 *target, float *power, float *angle)
{
    Vec4 pos;
    *power = 0.0f;
    *angle = 0.0f;
    if (target->w >= 0.0f) {
        float nearest = 3.4028235e+38f;
        float bestZ = 0.0f;
        for (int i = -1; i <= 1; i++) {
            input->stick.z = (float)i;
            const Vec4 *land = &FUN_000aea60(self, input, shot, power, angle);
            pos = *land * self->axis;
            float distance = fabsf(target->z - pos.z);
            if (nearest > distance) {
                pos.x = 0.0f;
                if (FUN_000e1f50(DAT_003e1e84, &pos, 0)) {
                    bestZ = (float)i;
                    nearest = distance;
                }
            }
        }
        input->stick.z = bestZ;
        float bestX = 0.0f;
        nearest = 3.4028235e+38f;
        for (int i = -1; i <= 1; i++) {
            input->stick.x = (float)i;
            const Vec4 *land = &FUN_000aea60(self, input, shot, power, angle);
            pos = *land * self->axis;
            float distance = fabsf(target->x - pos.x);
            if (nearest > distance) {
                pos.z = 6.5f * 0.9144f;
                if (FUN_000e1f50(DAT_003e1e84, &pos, 0)) {
                    bestX = (float)i;
                    nearest = distance;
                }
            }
        }
        input->stick.x = bestX;
    } else {
        float chance = Rand01() - 0.2f;
        if (chance < 0.0f)
            input->stick.x = -1.0f;
        else if (chance - 0.2f < 0.0f)
            input->stick.x = 1.0f;
        chance = Rand01() - 0.3f;
        if (chance < 0.0f)
            input->stick.z = 1.0f;
        else if (chance - 0.1f < 0.0f)
            input->stick.z = -1.0f;
    }
    pos = FUN_000aea60(self, input, shot, power, angle);
    return pos;
}
