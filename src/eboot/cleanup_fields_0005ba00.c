/* HSTMATCH module=EBOOT.BIN start=0x0005ba00 end=0x0005ba78 symbol=FUN_0005ba00 lang=c99 */
/* Clone of src/sharing_main/cleanup_fields_0005c688.c (hstclone.py tag u6cr2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ViewCamera of hst/view_camera.h, whose tables are pointers, and the casts are gone; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v16) corrected by an AI agent: simplified field cleanup branches and typed helpers; exact match verified; names and types await human review. */
#include "hst/view_camera.h"

extern void FUN_000009e4(void *);
extern void FUN_00000a00(void *);

/* Destructor: releases the two tables and, when asked, the object. */
ViewCamera *FUN_0005ba00(ViewCamera *self, short mode)
{
  if (self != 0) {
    if (self->tableA != 0) {
      FUN_000009e4(self->tableA);
      self->tableA = 0;
    }
    if (self->tableB != 0) {
      FUN_000009e4(self->tableB);
      self->tableB = 0;
    }
    if (mode > 0) {
      FUN_00000a00(self);
    }
  }
  return self;
}
