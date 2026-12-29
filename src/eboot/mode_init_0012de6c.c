/* HSTMATCH module=EBOOT.BIN start=0x0012de6c end=0x0012e028 symbol=FUN_0012de6c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag not recorded) corrected by an AI agent: the if/else chain is a switch, and
   the setters have their float parameter in its place; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the entry table is typed in the shared header, its entries are the MotionModel of hst/model.h, and each entry is read directly; exact match verified; names and types await
   human review. */
#include "hst/stage_obj.h"

typedef struct ForwardObj {
  char pad00[0x64];
  char unk64;             /* 0x64 */
} ForwardObj;

extern StageEntryHost *DAT_0033b574;
extern void *DAT_0034a114;
extern const char DAT_002bc410[];
extern ForwardObj *FUN_001cd594(void *);
extern void FUN_0027be4c(ForwardObj *, int, int);
extern void FUN_00055044(MotionModel *, const char *);
extern void FUN_000494d0(MotionModel **, float, int, int);
extern void FUN_00058ddc(MotionModel *, int, int);
extern void FUN_00058ec4(float, MotionModel *, int);
extern void FUN_00058f38(float, MotionModel *, int);
extern void FUN_0005f110(MotionModel *, float);
extern void FUN_00059084(MotionModel *, int);
extern void FUN_0012e7b4(StageObj *, void *);
extern void FUN_0012e898(StageObj *, void *, MotionModel **);

/* Sets the mode; for the entry modes prepares the entry chosen by idx, for FORWARD passes idx and arg on to the global object. */
void FUN_0012de6c(StageObj *self, int mode, int idx, int arg)
{
  MotionModel *entry;

  self->mode = mode;
  switch (mode) {
  case STAGE_MODE_ENTRY_A:
  case STAGE_MODE_ENTRY_B:
    self->entry = DAT_0033b574->entry[idx];
    FUN_00055044(*self->entry, DAT_002bc410);
    FUN_000494d0(self->entry, 65534.0f, 0, 1);
    entry = *self->entry;
    FUN_00058ddc(entry, 0, -1);
    entry->loop = 0;
    entry = *self->entry;
    FUN_00058ec4(1.0f, entry, -1);
    entry->unkc4 = 1.0f;
    entry = *self->entry;
    FUN_00058f38(0.0f, entry, -1);
    FUN_0005f110(entry, 0.0f);
    entry = *self->entry;
    FUN_00059084(entry, -1);
    entry->unkd0 = entry->unkc4;
    self->unk240 = 0;
    FUN_0012e7b4(self, self->data100);
    FUN_0012e898(self, self->data150, self->entry);
    break;
  case STAGE_MODE_FORWARD:
    if (FUN_001cd594(DAT_0034a114) != 0) {
      FUN_0027be4c(FUN_001cd594(DAT_0034a114), idx, arg);
    }
    break;
  }
  if (mode != STAGE_MODE_FORWARD) {
    if (FUN_001cd594(DAT_0034a114) != 0) {
      FUN_001cd594(DAT_0034a114)->unk64 = 0;
    }
  }
}
