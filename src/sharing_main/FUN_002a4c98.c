/* HSTMATCH module=hstp_trans_main.prx start=0x002a4c98 end=0x002a4ca4 symbol=FUN_002a4c98 lang=c99 */
/* Clone of src/eboot/FUN_0029368c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is the animated model that the callee takes; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Unk_002a4c98 {
    char pad00[0x78];
    MotionModel *model;       /* 0x78 */
};

extern void FUN_0005ffd8(MotionModel *self, void *data);

/* Draws the model with the default data. */
void FUN_002a4c98(struct Unk_002a4c98 *self)
{
  FUN_0005ffd8(self->model, 0);
}
