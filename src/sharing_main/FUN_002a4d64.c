/* HSTMATCH module=hstp_trans_main.prx start=0x002a4d64 end=0x002a4d70 symbol=FUN_002a4d64 lang=c99 */
/* Clone of src/eboot/FUN_00293758.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the position row of the model's matrix, not a number; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_002a4d64 {
    char pad00[0x78];
    Model *model;             /* 0x78 */
};

/* Position of the model. */
Float4 *FUN_002a4d64(struct Unk_002a4d64 *self)
{
  return &self->model->matrix.r3;
}
