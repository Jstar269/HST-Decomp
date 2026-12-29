/* HSTMATCH module=EBOOT.BIN start=0x0028a69c end=0x0028a6a8 symbol=FUN_0028a69c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is the animated model that the callee takes; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_0028a69c {
    char pad00[0x74];
    MotionModel *model;       /* 0x74 */
};

extern void FUN_0005f1e8(MotionModel *self, void *data);

/* Draws the model with the default data. */
void FUN_0028a69c(struct Unk_0028a69c *self)
{
  FUN_0005f1e8(self->model, 0);
}
