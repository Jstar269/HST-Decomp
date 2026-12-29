/* HSTMATCH module=EBOOT.BIN start=0x0012d868 end=0x0012d890 symbol=FUN_0012d868 lang=c99 */
/* Clone of src/sharing_main/FUN_00138d68.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the model's setter; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_0005f110(MotionModel *self, float time);

struct Unk_0012d868 {
    char pad0[4];
    MotionModel *model;     /* 0x04 */
};

void FUN_0012d868(struct Unk_0012d868 *self, float time)
{
  if (self->model != 0) {
    FUN_0005f110(self->model, time);
  }
}
