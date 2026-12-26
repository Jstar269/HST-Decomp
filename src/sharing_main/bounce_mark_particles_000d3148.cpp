/* HSTMATCH module=hstp_trans_main.prx start=0x000d3148 end=0x000d35bc symbol=FUN_000d3148 lang=c++ */
/* Reconstruction by an AI agent: port of bounce_mark_particles_000cf54c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Starts the particle effect of the bounce mark: 28 for a serve, otherwise (rally mode only) the number that belongs
   to the ball speed, the ball kind and the stage. */
#include "hst/bounce_mark.h"

#define MODE_RALLY 7
#define FAST_SPEED_SQ 376.36f   /* 19.4 squared */
#define SLOW_SPEED_SQ 225.0f    /* 15 squared */

extern "C" {
extern const MarkMat4 DAT_002cc260;     /* identity */
extern int DAT_0037c3dc;                /* ball kind, 0 to 2 */
extern MarkGame *DAT_003e19f0;
extern unsigned char DAT_003e1e44;
extern MarkRule *DAT_003e1e84;
extern MarkStage *DAT_003e95e0;
float FUN_00022500(const MarkVec4 *, const MarkVec4 *);
int FUN_00123394(MarkRally *);
void FUN_000d2350(void *, MarkMat4 *, int, float, float, int, float);
}

extern "C" void FUN_000d3148(BounceMark *self, int serve, MarkVec4 pos)
{
    MarkMat4 m = DAT_002cc260;
    m.r3 = pos;
    int id = 0;
    if (serve) {
        id = 28;
    } else {
        if (DAT_003e19f0->mode == MODE_RALLY) {
            MarkBall *ball = DAT_003e19f0->ball;
            MarkRally *rally = DAT_003e19f0->rally;
            bool kind2 = DAT_0037c3dc == 2;
            bool kind1 = DAT_0037c3dc == 1;
            bool kind0 = DAT_0037c3dc == 0;
            MarkVec4 v = ball->GetSpeed();
            float speed = FUN_00022500(&v, &v);
            if (DAT_003e1e44 && rally->needed > FUN_00123394(rally) && DAT_003e1e84->unk84 == 0 && DAT_003e1e84->unk5e == 0 && DAT_003e1e84->unk5f == 0) {
                id = 56;
            } else if (speed >= FAST_SPEED_SQ && rally->needed > FUN_00123394(rally) && DAT_003e1e84->unk84 == 0 && DAT_003e1e84->unk5e == 0 && DAT_003e1e84->unk5f == 0) {
                if (kind2) {
                    if (DAT_003e95e0->id == 9)
                        id = 55;
                    else
                        id = 34;
                } else if (kind1) {
                    int stage = DAT_003e95e0->id;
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
            } else if (rally->needed > FUN_00123394(rally) && (DAT_003e1e84->unk84 != 0 || DAT_003e1e84->unk5e != 0 || DAT_003e1e84->unk5f != 0)) {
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
    FUN_000d2350(DAT_003e19f0->effects->particles, &m, id, 3500.0f, 1.0f, 1, 0.0f);
}
