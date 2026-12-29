/* HSTMATCH module=EBOOT.BIN start=0x00103d80 end=0x00103f74 symbol=FUN_00103d80 lang=c++ */
/* Clone of src/sharing_main/init_object_matrices_001096ac.cpp (hstclone.py tag u1r5e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrix as the second base class of the layout; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

extern "C" {
extern const Mat4 DAT_002bc410;     /* identity */
extern const char DAT_00307b6c;
extern const char DAT_0030779c;
}

/* Constructor of a layout: its first base class, then its own fields and the two matrices. */
extern "C" MatrixLayout *FUN_00103d80(MatrixLayout *self, unsigned int param_2)
{
    self->vtable = &DAT_00307b6c;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->limit = 100000.0f;
    self->unk24 = 0;

    self->vtable = &DAT_0030779c;
    self->unk70 = 0;
    self->unk74 = -1;
    self->unk78 = 1.0f;
    self->unk7c = 1.0f;
    self->unkc0 = param_2;

    Mat4 *matrix = self;
    *matrix = DAT_002bc410;
    self->unk80 = DAT_002bc410;
    return self;
}
