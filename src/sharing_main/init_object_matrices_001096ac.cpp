/* HSTMATCH module=hstp_trans_main.prx start=0x001096ac end=0x001098a0 symbol=FUN_001096ac lang=c++ */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrix as the second base class of the layout; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

extern "C" {
extern const Mat4 DAT_002cc260;     /* identity */
extern const char DAT_003b0e38;
extern const char DAT_003b0a68;
}

/* Constructor of a layout: its first base class, then its own fields and the two matrices. */
extern "C" MatrixLayout *FUN_001096ac(MatrixLayout *self, unsigned int param_2)
{
    self->vtable = &DAT_003b0e38;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->limit = 100000.0f;
    self->unk24 = 0;

    self->vtable = &DAT_003b0a68;
    self->unk70 = 0;
    self->unk74 = -1;
    self->unk78 = 1.0f;
    self->unk7c = 1.0f;
    self->unkc0 = param_2;

    Mat4 *matrix = self;
    *matrix = DAT_002cc260;
    self->unk80 = DAT_002cc260;
    return self;
}
