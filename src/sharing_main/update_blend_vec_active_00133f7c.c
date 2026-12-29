/* HSTMATCH module=hstp_trans_main.prx start=0x00133f7c end=0x00133ffc symbol=FUN_00133f7c lang=c99 */
/* Clone of src/eboot/update_blend_vec_active_00128d0c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: typed Vec4 difference assignment and Vec3Pad local; readability pass; exact match verified; names and types await human review. */
#include "hst/avatar_move.h"

extern void FUN_0002245c(Float4 *, const Float4 *, const Float4 *); /* a - b */
extern void FUN_00022540(Float4 *, const Float4 *); /* normalise */
extern float FUN_0000c6f4(float, float); /* heading from a horizontal direction */

/* While the reference is active, turns the direction to it into the new heading. */
void FUN_00133f7c(AvatarMove *self)
{
    Float4 diff;
    Float4 unit;
    Float4 tmp;

    if (self->active != 0) {
        FUN_0002245c(&tmp, &self->ref_pos, &self->pos);
        diff = tmp;
        self->prev_angle = self->angle;
        FUN_00022540(&unit, &diff);
        unit.w = 0;
        self->angle = FUN_0000c6f4(unit.x, unit.z);
    }
}
