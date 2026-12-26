/* HSTMATCH module=hstp_trans_main.prx start=0x001324b0 end=0x00132578 symbol=FUN_001324b0 lang=c++ */
/* Clone of src/eboot/heading_compare_00127240.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/avatar_move.h"
#include "hst/look_obj.h"

extern "C" float FUN_0000c6f4(float, float);
extern "C" void FUN_0002245c(LookVec4 *, const Float4 *, const Float4 *);
extern "C" void FUN_00022540(LookVec4 *, const Float4 *);
extern "C" float fabsf(float);

static inline LookVec4 direction(const Float4 &input)
{
    LookVec4 result;
    FUN_00022540(&result, &input);
    result.w = 0.0f;
    return result;
}

static inline LookVec4 subtract(const Float4 &a, const Float4 &b)
{
    LookVec4 result;
    FUN_0002245c(&result, &a, &b);
    return result;
}

extern "C" int FUN_001324b0(AvatarMove *self)
{
    if (!(fabsf(self->angle - self->prev_angle) < 0.001f) || self->active != 0) {
        LookVec4 a = direction(self->unk100);
        float angle = FUN_0000c6f4(a.x, a.z);
        LookVec4 b = subtract(self->ref_pos, self->pos);
        float other = FUN_0000c6f4(b.x, b.z);
        if (fabsf(other - angle) < 0.001f)
            return 1;
    }
    return 0;
}
