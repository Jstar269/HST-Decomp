/* HSTMATCH module=hstp_trans_main.prx start=0x0029be90 end=0x0029be9c symbol=FUN_0029be90 lang=c99 */
/* Clone of src/eboot/FUN_0028a69c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is the animated model that the callee takes; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_0029be90 {
    char pad00[0x74];
    MotionModel *model;       /* 0x74 */
};

extern void FUN_0005ffd8(MotionModel *self, void *data);

/* Draws the model with the default data. */
void FUN_0029be90(struct Unk_0029be90 *self)
{
  FUN_0005ffd8(self->model, 0);
}
