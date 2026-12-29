/* HSTMATCH module=hstp_trans_main.prx start=0x0029c1a0 end=0x0029c1ac symbol=FUN_0029c1a0 lang=c99 */
/* Clone of src/eboot/FUN_0028a9ac.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the position row of the model's matrix, not a number; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_0029c1a0 {
    char pad00[0x74];
    Model *model;             /* 0x74 */
};

/* Position of the model. */
Float4 *FUN_0029c1a0(struct Unk_0029c1a0 *self)
{
  return &self->model->matrix.r3;
}
