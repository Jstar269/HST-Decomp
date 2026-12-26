/* HSTMATCH module=EBOOT.BIN start=0x00127240 end=0x00127308 symbol=FUN_00127240 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/avatar_move.h"
#include "hst/look_obj.h"

extern "C" float FUN_0000c6dc(float, float);
extern "C" void FUN_00022434(LookVec4 *, const Float4 *, const Float4 *);
extern "C" void FUN_00022518(LookVec4 *, const Float4 *);
extern "C" float fabsf(float);

static inline LookVec4 direction(const Float4 &input)
{
    LookVec4 result;
    FUN_00022518(&result, &input);
    result.w = 0.0f;
    return result;
}

static inline LookVec4 subtract(const Float4 &a, const Float4 &b)
{
    LookVec4 result;
    FUN_00022434(&result, &a, &b);
    return result;
}

extern "C" int FUN_00127240(AvatarMove *self)
{
    if (!(fabsf(self->angle - self->prev_angle) < 0.001f) || self->active != 0) {
        LookVec4 a = direction(self->unk100);
        float angle = FUN_0000c6dc(a.x, a.z);
        LookVec4 b = subtract(self->ref_pos, self->pos);
        float other = FUN_0000c6dc(b.x, b.z);
        if (fabsf(other - angle) < 0.001f)
            return 1;
    }
    return 0;
}
