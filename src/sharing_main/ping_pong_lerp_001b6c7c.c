/* HSTMATCH module=hstp_trans_main.prx start=0x001b6c7c end=0x001b6e14 symbol=FUN_001b6c7c lang=c99 */
/* Clone of src/eboot/ping_pong_lerp_001a96b0.c (hstclone.py tag u1r5s) corrected by an AI agent (Codex, gpt-6.3-astra): use the camera position member; exact match verified; names and types await human review. */
#define PINGPONG_HALF 30
#define PINGPONG_HALF_F 30.0f
#define PINGPONG_PERIOD 60

#include "hst/view_params.h"

typedef struct Obj {
    char pad[16];
    Float4 v10;  /* 0x10 copied to the global object's vector */
    Float4 p20;  /* 0x20 first end point */
    Float4 p30;  /* 0x30 second end point */
} Obj;

extern ViewParams *DAT_003da704;
extern int DAT_003eaac4; /* step counter */
extern char DAT_00389740[];

extern void *FUN_0020de40(void);
extern int FUN_00066a84(void *, const char *, int);
extern void FUN_0005d724(void *, int, const Float4 *);

void FUN_001b6c7c(Obj *o)
{
    /* Copy the vector into the global object, then step the interpolation. */
    Float4 *dst = &DAT_003da704->vec1d0;
    dst->x = o->v10.x;
    dst->y = o->v10.y;
    dst->z = o->v10.z;
    dst->w = o->v10.w;

    void *obj = FUN_0020de40();
    if (FUN_00066a84(obj, DAT_00389740, 1) == 0) {
        return;
    }

    int count = DAT_003eaac4 + 1;
    DAT_003eaac4 = count;
    if (count >= PINGPONG_PERIOD) {
        count = 0;
        DAT_003eaac4 = 0;
    }

    Float4 result;
    int rem = count % PINGPONG_HALF;

    if (count >= PINGPONG_HALF) {
        float t = (float)rem;
        result.x = o->p30.x + t * (o->p20.x - o->p30.x) / PINGPONG_HALF_F;
        result.y = o->p30.y + t * (o->p20.y - o->p30.y) / PINGPONG_HALF_F;
        result.z = o->p30.z + t * (o->p20.z - o->p30.z) / PINGPONG_HALF_F;
        result.w = 1.0f;
    } else {
        float t = (float)rem;
        result.x = o->p20.x + t * (o->p30.x - o->p20.x) / PINGPONG_HALF_F;
        result.y = o->p20.y + t * (o->p30.y - o->p20.y) / PINGPONG_HALF_F;
        result.z = o->p20.z + t * (o->p30.z - o->p20.z) / PINGPONG_HALF_F;
        result.w = 1.0f;
    }

    FUN_0005d724(DAT_003da704, 0, &result);
}
