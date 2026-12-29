/* HSTMATCH module=hstp_trans_main.prx start=0x0005ffd8 end=0x00060020 symbol=FUN_0005ffd8 lang=c99 */
/* Clone of src/eboot/finish_0005f1e8.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h and the casts are gone; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_0005e7a8(Motion *motion, float frame);
extern void FUN_00056344(Model *self, void *data);

/* Brings the motion to its frame and draws the model. */
void FUN_0005ffd8(MotionModel *self, void *data)
{
  if (self->motion != 0) {
    FUN_0005e7a8(self->motion, self->frame);
  }
  FUN_00056344(&self->model, data);
}
