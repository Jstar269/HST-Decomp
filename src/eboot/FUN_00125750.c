/* HSTMATCH module=EBOOT.BIN start=0x00125750 end=0x001258bc symbol=FUN_00125750 lang=c99 */
/* Reconstruction by an AI agent (lane dsn4); corrected by an AI agent (Codex, gpt-6.3-astra): read the timing, camera and input vectors through members; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/actor_state.h"

#include "hst/chara_player.h"

extern StateRow DAT_0033b584[];
extern CharaScene *DAT_003386b0;
extern int DAT_00340284;
extern float DAT_002da1ec;
extern int DAT_002da1f0;

int FUN_00131a78(int, int);
float FUN_000224d8(Float4 *, Float4 *);
float FUN_00022e44(float);
void FUN_0021624c(int, Float4 *, Float4 *);
void FUN_00130b3c(int, int);

void FUN_00125750(ActorState *param_1, ActorVectors *vectors)
{
    Float4 v1_vec;
    Float4 v2_vec;
    Float4 v0_vec;

    int id = param_1->stateIdx;
    char mode = DAT_0033b584[id].unk4d;
    if (mode == 0) {
        return;
    }

    SceneTiming *v1 = DAT_003386b0->timing;
    int s2 = v1->unk58;
    int v0 = FUN_00131a78(DAT_00340284, mode);
    if ((float)s2 != (float)v0) {
        return;
    }

    PlayerCamera *p = DAT_003386b0->cam;
    v0_vec.x = p->x;
    v0_vec.y = p->y;
    v0_vec.z = p->z;
    v0_vec.w = p->w;

    float len_sq = FUN_000224d8(&v0_vec, &v0_vec);
    float speed = FUN_00022e44(len_sq);
    if (!(speed * 3.6f >= DAT_002da1ec)) {
        return;
    }

    Float4 *p2 = &vectors->first;
    v1_vec.x = p2->x;
    v1_vec.y = p2->y;
    v1_vec.z = p2->z;
    v1_vec.w = p2->w;

    Float4 *p3 = &vectors->second;
    v2_vec.x = p3->x;
    v2_vec.y = p3->y;
    v2_vec.z = p3->z;
    v2_vec.w = p3->w;

    FUN_0021624c(param_1->unk54, &v1_vec, &v2_vec);
    FUN_00130b3c(DAT_00340284, DAT_002da1f0);
}
