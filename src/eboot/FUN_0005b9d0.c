/* HSTMATCH module=EBOOT.BIN start=0x0005b9d0 end=0x0005ba00 symbol=FUN_0005b9d0 lang=c99 */
/* Clone of src/sharing_main/FUN_0005c658.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the source object is a parameter again (this is the camera's copy constructor), with the type of hst/view_camera.h; exact match verified; names and types await human review. */
#include "hst/view_camera.h"

extern ViewCamera *FUN_0005ba78(ViewCamera *self, const ViewCamera *src);

/* Copy constructor: no tables yet, then the assignment. */
ViewCamera *FUN_0005b9d0(ViewCamera *self, const ViewCamera *src)
{
  self->tableA = 0;
  self->tableB = 0;
  FUN_0005ba78(self, src);
  return self;
}
