/* HSTMATCH module=EBOOT.BIN start=0x000cf54c end=0x000cf9c0 symbol=FUN_000cf54c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Starts the particle effect of the bounce mark: 28 for a serve, otherwise (rally mode only) the number that belongs
   to the ball speed, the ball kind and the stage. */
#include "hst/bounce_mark.h"

#define MODE_RALLY 7
#define FAST_SPEED_SQ 376.36f   /* 19.4 squared */
#define SLOW_SPEED_SQ 225.0f    /* 15 squared */

extern "C" {
extern const MarkMat4 DAT_002bc410;     /* identity */
extern int DAT_002d5a8c;                /* ball kind, 0 to 2 */
extern MarkGame *DAT_003386b0;
extern unsigned char DAT_00338b04;
extern MarkRule *DAT_00338b44;
extern MarkStage *DAT_003402a0;
float FUN_000224d8(const MarkVec4 *, const MarkVec4 *);
int FUN_001181c0(MarkRally *);
void FUN_000ce754(void *, MarkMat4 *, int, float, float, int, float);
}

extern "C" void FUN_000cf54c(BounceMark *self, int serve, MarkVec4 pos)
{
    MarkMat4 m = DAT_002bc410;
    m.r3 = pos;
    int id = 0;
    if (serve) {
        id = 28;
    } else {
        if (DAT_003386b0->mode == MODE_RALLY) {
            MarkBall *ball = DAT_003386b0->ball;
            MarkRally *rally = DAT_003386b0->rally;
            bool kind2 = DAT_002d5a8c == 2;
            bool kind1 = DAT_002d5a8c == 1;
            bool kind0 = DAT_002d5a8c == 0;
            MarkVec4 v = ball->GetSpeed();
            float speed = FUN_000224d8(&v, &v);
            if (DAT_00338b04 && rally->needed > FUN_001181c0(rally) && DAT_00338b44->unk84 == 0 && DAT_00338b44->unk5e == 0 && DAT_00338b44->unk5f == 0) {
                id = 56;
            } else if (speed >= FAST_SPEED_SQ && rally->needed > FUN_001181c0(rally) && DAT_00338b44->unk84 == 0 && DAT_00338b44->unk5e == 0 && DAT_00338b44->unk5f == 0) {
                if (kind2) {
                    if (DAT_003402a0->id == 9)
                        id = 55;
                    else
                        id = 34;
                } else if (kind1) {
                    int stage = DAT_003402a0->id;
                    if (stage == 2)
                        id = 32;
                    else if (stage == 4)
                        id = 50;
                    else if (stage == 7)
                        id = 51;
                    else if (stage == 16)
                        id = 52;
                    else if (stage == 17)
                        id = 53;
                    else
                        id = 54;
                } else if (kind0) {
                    id = 33;
                }
            } else if (speed <= SLOW_SPEED_SQ) {
                id = 30;
            } else if (rally->needed > FUN_001181c0(rally) && (DAT_00338b44->unk84 != 0 || DAT_00338b44->unk5e != 0 || DAT_00338b44->unk5f != 0)) {
                id = 35;
            } else if (speed <= FAST_SPEED_SQ && speed >= SLOW_SPEED_SQ) {
                if (kind2)
                    id = 27;
                if (kind1)
                    id = 29;
                if (kind0)
                    id = 8;
            } else {
                if (kind2)
                    id = 27;
                if (kind1)
                    id = 29;
                if (kind0)
                    id = 8;
            }
        } else {
            return;
        }
    }
    FUN_000ce754(DAT_003386b0->effects->particles, &m, id, 3500.0f, 1.0f, 1, 0.0f);
}
