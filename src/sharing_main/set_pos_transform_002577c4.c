/* HSTMATCH module=hstp_trans_main.prx start=0x002577c4 end=0x0025787c symbol=FUN_002577c4 lang=c99 */
/* Clone of src/eboot/set_pos_transform_002475bc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-s256a/v2) corrected by an AI agent: Vec4 struct value copy, explicit field assignments for subsequent float stores; readability pass; exact match verified; names and types await human review. */
#include "hst/posed_obj.h"

typedef struct {
    float x, y, z, w;
} Vec4;

extern void FUN_00055be8(void *, Vec4 *);

/* Apply a position to the sub-objects (the second one unless the state is 150 or 151) and store it in both position slots. */
void FUN_002577c4(PosedObj *self, const Vec4 *pos)
{
    Vec4 local_pos = *pos;
    FUN_00055be8(self->sub_e0, &local_pos);
    if (self->state != 150 && self->state != 151) {
        FUN_00055be8(self->sub_290, &local_pos);
    }
    self->pos[0] = local_pos.x;
    self->pos[1] = local_pos.y;
    self->pos[2] = local_pos.z;
    self->pos[3] = local_pos.w;
    self->pos2[0] = self->pos[0];
    self->pos2[1] = self->pos[1];
    self->pos2[2] = self->pos[2];
    self->pos2[3] = self->pos[3];
}
