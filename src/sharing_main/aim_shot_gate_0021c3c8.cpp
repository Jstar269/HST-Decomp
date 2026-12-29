/* HSTMATCH module=hstp_trans_main.prx start=0x0021c3c8 end=0x0021c5d4 symbol=FUN_0021c3c8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, first in C by lane fm8; corrected by an AI agent (Claude Code, claude-opus-5-6): written again in C++ with the types of hst/player_ai.h, whose Path::At holds the test and the `count - 1`; exact match verified; names and types await human review. */
/* PlayerAI: whether the computer player lets the ball go. Yes when the point is already lost for the other side, and in
   the first stroke of a rally when the rules say so (unk61). Otherwise only for a ball that comes from the other side:
   by chance it sees that the first bounce lies outside the court. */
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#include "hst/player_ai.h"

#define RULES DAT_003e1e84
#define GAME DAT_003e19f0
#define Random FUN_0001342c
#define BaseParam FUN_0022492c
#define OwnParam FUN_002248ac
#define InCourt FUN_000e1f50
#define DebugPrint FUN_002164c4

extern "C" {
extern Rules *RULES;
extern Game *GAME;
extern const float DAT_00397bb4;
extern const char DAT_00397bb8[];
unsigned Random(void);
AIParam *BaseParam(PlayerAI *);
AIParam *OwnParam(PlayerAI *);
int InCourt(Rules *, const Vec4 *, int);
void DebugPrint(const char *, ...);
}

static inline float Max(const float &a, const float &b) { return a > b ? a : b; }
static inline float Rand01() { return 4.656613e-10f * (float)(int)(Random() & 0xfffff800); }
static inline bool Chance(float rate) { return Rand01() < 0.01f * rate; }

extern "C" int FUN_0021c3c8(PlayerAI *self)
{
    if (RULES->lostSide == (self->side ^ 1))
        return 1;
    Ball *ball = GAME->ball;
    const BallTrack &track = ball->track;
    if ((self->side ^ 1) == ball->side) {
        if (RULES->rally == 1 && RULES->unk61)
            return 1;
        if (self->dir.z * ball->pos.z < 0.0f) {
            if (Chance(Max(DAT_00397bb4, BaseParam(self)->outBall + OwnParam(self)->outBall))) {
                if (ball->hitter >= 0 && track.bounces.Size() > 0) {
                    Vec4 place = track.bounces.At(0).pos * GAME->player[ball->hitter]->Dir();
                    if (!InCourt(RULES, &place, RULES->rally == 1)) {
                        DebugPrint(DAT_00397bb8);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
