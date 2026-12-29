/* HSTMATCH module=EBOOT.BIN start=0x00293758 end=0x00293764 symbol=FUN_00293758 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the position row of the model's matrix, not a number; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_00293758 {
    char pad00[0x78];
    Model *model;             /* 0x78 */
};

/* Position of the model. */
Float4 *FUN_00293758(struct Unk_00293758 *self)
{
  return &self->model->matrix.r3;
}
