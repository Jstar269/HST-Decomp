/* HSTMATCH module=EBOOT.BIN start=0x0005f1e8 end=0x0005f230 symbol=FUN_0005f1e8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h and the casts are gone; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_0005d98c(Motion *motion, float frame);
extern void FUN_00055798(Model *self, void *data);

/* Brings the motion to its frame and draws the model. */
void FUN_0005f1e8(MotionModel *self, void *data)
{
  if (self->motion != 0) {
    FUN_0005d98c(self->motion, self->frame);
  }
  FUN_00055798(&self->model, data);
}
