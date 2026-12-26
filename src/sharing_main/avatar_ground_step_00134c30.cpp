/* HSTMATCH module=hstp_trans_main.prx start=0x00134c30 end=0x00134de4 symbol=FUN_00134c30 lang=c++ */
/* Reconstruction by an AI agent: port of avatar_ground_step_001299c0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

enum { STATE_FALLEN = 12 };

struct Route;
struct World;

struct Avatar {
    char pad000[0x190];
    int state;                  /* 0x190 */
    char pad194[0x1b0 - 0x194];
    Vec4 pos;                   /* 0x1b0 */
    Vec4 last_pos;              /* 0x1c0 */
    char pad1d0[0x1f0 - 0x1d0];
    Vec4 normal;                /* 0x1f0 */
    char pad200[0x224 - 0x200];
    int ground_id;              /* 0x224 */
    char pad228[0x230 - 0x228];
    Vec4 shadow_pos;            /* 0x230 */
    Vec4 shadow_normal;         /* 0x240 */
    char pad250[0x32c - 0x250];
    unsigned char pushed;       /* 0x32c */
    char pad32d[0x370 - 0x32d];
    char route[1];              /* 0x370 */
};

extern "C" {
extern World *DAT_003e48b4;
extern float DAT_00381444;        /* heights of the probes */
extern float DAT_00381448;
extern float DAT_0038144c;
extern float DAT_00381450;
int FUN_001341d0(Avatar *, Vec4 *pos, float height);
void FUN_00137c20(void *route, Vec4 *pos);
int FUN_00138c5c(World *);
unsigned char FUN_00134494(float up, float down, Vec4 *pos, Vec4 *normal, int *id);
int FUN_00134624(float height, Vec4 *pos, Vec4 *from, int *id);
}

/* Moves an avatar to its place on the ground; returns whether there is ground under it. */
extern "C" int FUN_00134c30(Avatar *self, int push)
{
    Vec4 pos = self->pos;
    if (push && FUN_001341d0(self, &pos, DAT_00381448) && self->pushed) {
        switch (self->state) {
        case STATE_FALLEN:
            pos = self->last_pos;
            FUN_00137c20(self->route, &pos);
            break;
        }
    }
    if (!DAT_003e48b4 || !FUN_00138c5c(DAT_003e48b4))
        return 1;
    unsigned char found = FUN_00134494(DAT_00381444, 0.0f, &pos, &self->normal, &self->ground_id);
    int grounded = 1;
    if (!found)
        grounded = 0;
    Vec4 from = self->last_pos;
    int id = 0;
    if (self->state != STATE_FALLEN)
        FUN_00134624(DAT_00381448, &pos, &from, &id);
    self->pos = pos;
    self->shadow_pos = self->pos;
    FUN_00134494(DAT_0038144c, DAT_00381450, &self->shadow_pos, &self->shadow_normal, &self->ground_id);
    return grounded;
}
