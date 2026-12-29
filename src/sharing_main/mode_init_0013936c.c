/* HSTMATCH module=hstp_trans_main.prx start=0x0013936c end=0x00139554 symbol=FUN_0013936c lang=c99 */
/* Reconstruction by an AI agent: port of mode_init_0012de6c.c from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the entry table is typed in the shared header, its entries are the MotionModel of hst/model.h; exact match verified; names and types await human review. */
#include "hst/stage_obj.h"

typedef struct ForwardObj {
  char pad00[0x64];
  char unk64;             /* 0x64 */
} ForwardObj;

extern StageEntryHost *DAT_003e48b4;
extern void *DAT_003f344c;
extern const char DAT_002cc260[];
extern const char DAT_00381f60[];
extern const char DAT_00381f8c[];
extern const char DAT_00381f9c[];
extern void FUN_00139554(const char *, ...);
extern ForwardObj *FUN_001dbc70(void *);
extern void FUN_0028d130(ForwardObj *, int, int);
extern void FUN_00055b64(MotionModel *, const char *);
extern void FUN_00049380(MotionModel **, float, int, int);
extern void FUN_00059ac0(MotionModel *, int, int);
extern void FUN_00059ba8(float, MotionModel *, int);
extern void FUN_00059c1c(float, MotionModel *, int);
extern void FUN_0005ff00(MotionModel *, float);
extern void FUN_00059d68(MotionModel *, int);
extern void FUN_00139d0c(StageObj *, void *);
extern void FUN_00139df0(StageObj *, void *, MotionModel **);

/* Sets the mode; for the entry modes prepares the entry chosen by idx, for FORWARD passes idx and arg on to the global object. */
void FUN_0013936c(StageObj *self, int mode, int idx, int arg)
{
  MotionModel *entry;

  self->mode = mode;
  switch (mode) {
  case STAGE_MODE_ENTRY_A:
  case STAGE_MODE_ENTRY_B:
    self->entry = DAT_003e48b4->entry[idx];
    if (!self->entry) {
      FUN_00139554(DAT_00381f60, DAT_00381f8c, DAT_00381f9c, 88);
      for (;;) {}
    }
    FUN_00055b64(*self->entry, DAT_002cc260);
    FUN_00049380(self->entry, 65534.0f, 0, 1);
    entry = *self->entry;
    FUN_00059ac0(entry, 0, -1);
    entry->loop = 0;
    entry = *self->entry;
    FUN_00059ba8(1.0f, entry, -1);
    entry->unkc4 = 1.0f;
    entry = *self->entry;
    FUN_00059c1c(0.0f, entry, -1);
    FUN_0005ff00(entry, 0.0f);
    entry = *self->entry;
    FUN_00059d68(entry, -1);
    entry->unkd0 = entry->unkc4;
    self->unk240 = 0;
    FUN_00139d0c(self, self->data100);
    FUN_00139df0(self, self->data150, self->entry);
    break;
  case STAGE_MODE_FORWARD:
    if (FUN_001dbc70(DAT_003f344c) != 0) {
      FUN_0028d130(FUN_001dbc70(DAT_003f344c), idx, arg);
    }
    break;
  }
  if (mode != STAGE_MODE_FORWARD) {
    if (FUN_001dbc70(DAT_003f344c) != 0) {
      FUN_001dbc70(DAT_003f344c)->unk64 = 0;
    }
  }
}
