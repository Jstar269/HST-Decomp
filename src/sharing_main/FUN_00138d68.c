/* HSTMATCH module=hstp_trans_main.prx start=0x00138d68 end=0x00138d90 symbol=FUN_00138d68 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the model's setter; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_0005ff00(MotionModel *self, float time);

struct Unk_00138d68 {
    char pad0[4];
    MotionModel *model;     /* 0x04 */
};

void FUN_00138d68(struct Unk_00138d68 *self, float time)
{
  if (self->model != 0) {
    FUN_0005ff00(self->model, time);
  }
}
