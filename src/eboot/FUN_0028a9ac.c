/* HSTMATCH module=EBOOT.BIN start=0x0028a9ac end=0x0028a9b8 symbol=FUN_0028a9ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the position row of the model's matrix, not a number; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_0028a9ac {
    char pad00[0x74];
    Model *model;             /* 0x74 */
};

/* Position of the model. */
Float4 *FUN_0028a9ac(struct Unk_0028a9ac *self)
{
  return &self->model->matrix.r3;
}
