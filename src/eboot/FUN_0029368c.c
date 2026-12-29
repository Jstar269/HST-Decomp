/* HSTMATCH module=EBOOT.BIN start=0x0029368c end=0x00293698 symbol=FUN_0029368c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is the animated model that the callee takes; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_0029368c {
    char pad00[0x78];
    MotionModel *model;       /* 0x78 */
};

extern void FUN_0005f1e8(MotionModel *self, void *data);

/* Draws the model with the default data. */
void FUN_0029368c(struct Unk_0029368c *self)
{
  FUN_0005f1e8(self->model, 0);
}
