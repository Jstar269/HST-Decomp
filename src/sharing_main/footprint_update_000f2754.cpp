/* HSTMATCH module=hstp_trans_main.prx start=0x000f2754 end=0x000f2c7c symbol=FUN_000f2754 lang=c++ */
/* Reconstruction by an AI agent: port of footprint_update_000ed08c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the footprints: while a player is in the running motion, each foot that touches the ground
   leaves a print and a puff that depends on the court surface. */
#include "hst/footprint_mgr.h"

extern FootGame *DAT_003e19f0;
extern const FootMat DAT_002cc260;      /* identity */

extern "C" {
int FUN_000b667c(FootPlayer *);
FootMat FUN_00055d60(FootModel *, int);
void FUN_000224c0(FootVec *, const FootVec *, float);
void FUN_000f224c(FootprintMgr *, unsigned, float, const FootMat *, int, int, float);
void FUN_0004d64c(FootMat *, FootMat *, float);
int FUN_000ce044(void);
void FUN_000d2350(int, FootMat *, int, float, float, int, float);
}

inline void AddPrint(FootprintMgr *self, int player, FootMat &m)
{
    if (self->records[player].large) {
        FUN_000224c0(&m.r2, &m.r2, -1.0f);
        FUN_000f224c(self, player, 1.4f, &m, 30, 2, 64.0f);
    } else {
        FUN_000f224c(self, player, 1.0f, &m, 30, 2, 64.0f);
    }
}

extern "C" void FUN_000f2754(FootprintMgr *self)
{
    for (int i = 0; i < 4; i++) {
        FootPlayer *player = DAT_003e19f0->players[i];
        if (player != 0) {
            bool step = false;
            FootMat m = DAT_002cc260;
            FootModel *model = player->motion->model;
            m = model->matrix;
            if (FUN_000b667c(player)) {
                FootVec a = FUN_00055d60(model, self->records[i].bones.a).r3;
                FootVec b = FUN_00055d60(model, self->records[i].bones.b).r3;
                FootRecord *rec = &self->records[i];
                int &state = rec->state;
                if (state == 0 && a.y > -0.005f) {
                    state = 1;
                    m.r3 = a;
                    m.r3.y = -0.05f;
                    step = true;
                    AddPrint(self, i, m);
                } else if (state == 1 && b.y > -0.005f) {
                    state = 0;
                    m.r3 = b;
                    m.r3.y = -0.05f;
                    step = true;
                    AddPrint(self, i, m);
                } else if (state == 2 && rec->times.start >= model->time) {
                    state = 1;
                }
                if (step) {
                    FootMat puff = m;
                    FUN_0004d64c(&puff, &puff, 3.14159265f);
                    int kind;
                    if (FUN_000ce044() == 2)
                        kind = 41;
                    else if (FUN_000ce044() == 0)
                        kind = 39;
                    else
                        kind = 40;
                    FUN_000d2350(DAT_003e19f0->effects->sprite, &puff, kind, 3000.0f, 1.0f, 1, 0.0f);
                }
            }
        }
    }
}
