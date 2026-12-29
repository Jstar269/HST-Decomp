/* HSTMATCH module=hstp_trans_main.prx start=0x00130984 end=0x00130af0 symbol=FUN_00130984 lang=c99 */
/* Clone of src/eboot/FUN_00125750.c (hstclone.py tag dsn45): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the timing, camera and input vectors through members; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/actor_state.h"

#include "hst/chara_player.h"

extern StateRow DAT_003e48c4[];
extern CharaScene *DAT_003e19f0;
extern int DAT_003e95c4;
extern float DAT_00381218;
extern int DAT_0038121c;

int FUN_0013d030(int, int);
float FUN_00022500(Float4 *, Float4 *);
float FUN_00022e6c(float);
void FUN_00225250(int, Float4 *, Float4 *);
void FUN_0013c0f4(int, int);

void FUN_00130984(ActorState *param_1, ActorVectors *vectors)
{
    Float4 v1_vec;
    Float4 v2_vec;
    Float4 v0_vec;

    int id = param_1->stateIdx;
    char mode = DAT_003e48c4[id].unk4d;
    if (mode == 0) {
        return;
    }

    SceneTiming *v1 = DAT_003e19f0->timing;
    int s2 = v1->unk58;
    int v0 = FUN_0013d030(DAT_003e95c4, mode);
    if ((float)s2 != (float)v0) {
        return;
    }

    PlayerCamera *p = DAT_003e19f0->cam;
    v0_vec.x = p->x;
    v0_vec.y = p->y;
    v0_vec.z = p->z;
    v0_vec.w = p->w;

    float len_sq = FUN_00022500(&v0_vec, &v0_vec);
    float speed = FUN_00022e6c(len_sq);
    if (!(speed * 3.6f >= DAT_00381218)) {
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

    FUN_00225250(param_1->unk54, &v1_vec, &v2_vec);
    FUN_0013c0f4(DAT_003e95c4, DAT_0038121c);
}
