/* HSTMATCH module=EBOOT.BIN start=0x001299c0 end=0x00129b74 symbol=FUN_001299c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern World *DAT_0033b574;
extern float DAT_002da3c4;        /* heights of the probes */
extern float DAT_002da3c8;
extern float DAT_002da3cc;
extern float DAT_002da3d0;
int FUN_00128f60(Avatar *, Vec4 *pos, float height);
void FUN_0012c7b4(void *route, Vec4 *pos);
int FUN_0012d75c(World *);
unsigned char FUN_00129224(float up, float down, Vec4 *pos, Vec4 *normal, int *id);
int FUN_001293b4(float height, Vec4 *pos, Vec4 *from, int *id);
}

/* Moves an avatar to its place on the ground; returns whether there is ground under it. */
extern "C" int FUN_001299c0(Avatar *self, int push)
{
    Vec4 pos = self->pos;
    if (push && FUN_00128f60(self, &pos, DAT_002da3c8) && self->pushed) {
        switch (self->state) {
        case STATE_FALLEN:
            pos = self->last_pos;
            FUN_0012c7b4(self->route, &pos);
            break;
        }
    }
    if (!DAT_0033b574 || !FUN_0012d75c(DAT_0033b574))
        return 1;
    unsigned char found = FUN_00129224(DAT_002da3c4, 0.0f, &pos, &self->normal, &self->ground_id);
    int grounded = 1;
    if (!found)
        grounded = 0;
    Vec4 from = self->last_pos;
    int id = 0;
    if (self->state != STATE_FALLEN)
        FUN_001293b4(DAT_002da3c8, &pos, &from, &id);
    self->pos = pos;
    self->shadow_pos = self->pos;
    FUN_00129224(DAT_002da3cc, DAT_002da3d0, &self->shadow_pos, &self->shadow_normal, &self->ground_id);
    return grounded;
}
