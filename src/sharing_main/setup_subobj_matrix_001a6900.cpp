/* HSTMATCH module=hstp_trans_main.prx start=0x001a6900 end=0x001a6b24 symbol=FUN_001a6900 lang=c++ */
/* Clone of src/eboot/setup_subobj_matrix_00199f78.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the target has its matrix as a second base (hst/target_items.h), which is where the compiler's null test comes from; exact match verified; names and types await human review. */
#include "hst/target_items.h"

/* An object whose matrix, at 0x30, is its second base, with a scale value behind it. */
struct TransformTarget : public TargetObject {
    char pad70[8];
    float scale;       /* 0x78 */
};

struct Screen {
    char pad[4];
    TransformTarget **target;   /* 0x04 handle of the object whose matrix is rebuilt */
    char pad2[0x5c - 8];
    float scale;       /* 0x5c */
    TargetMatrix mtx;            /* 0x60 */
};

extern "C" {
extern const TargetMatrix DAT_002cc260;
void FUN_00022598(TargetMatrix &, TargetMatrix &, const TargetMatrix &);
void FUN_00108dac(Screen *);
}

/* Reset the target's matrix to identity with the screen centre (240, 136) as translation, then scale it and apply the screen matrix. */
extern "C" void FUN_001a6900(Screen *self)
{
    TargetMatrix scale_mat = DAT_002cc260;
    scale_mat.r0.x = self->scale;
    scale_mat.r1.y = self->scale;

    SetMatrix(*self->target, DAT_002cc260);

    (*self->target)->r3.x = 240.0f;
    (*self->target)->r3.y = 136.0f;
    (*self->target)->scale = self->scale;

    FUN_00022598(**self->target, **self->target, scale_mat);
    FUN_00022598(**self->target, **self->target, self->mtx);
    FUN_00108dac(self);
}
