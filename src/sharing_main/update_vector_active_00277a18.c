/* HSTMATCH module=hstp_trans_main.prx start=0x00277a18 end=0x00277a98 symbol=FUN_00277a18 lang=c99 */
/* Clone of src/eboot/update_vector_active_00266a9c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: typed Vec4 difference assignment and Vec3Pad local; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mover.h"

struct Vec4 {
    float x, y, z, w;
};

struct Vec3Pad {
    float x, y, z;
    int pad;
};

extern void FUN_0002245c(struct Vec4 *, const void *, const void *);
extern void FUN_00022540(struct Vec3Pad *, const void *);
extern float FUN_0000c6f4(float, float);

/* While the update flag is set: heading = atan2(x, z) of (latched vector - current vector). */
void FUN_00277a18(Mover *self)
{
    struct Vec4 diff;
    struct Vec3Pad dir;
    struct Vec4 raw;

    if (self->unk160 != 0) {
        FUN_0002245c(&raw, self->unk150, self->unk130);
        diff = raw;
        self->prevHeading = self->heading;
        FUN_00022540(&dir, &diff);
        dir.pad = 0;
        self->heading = FUN_0000c6f4(dir.x, dir.z);
    }
}
