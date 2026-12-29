/* HSTMATCH module=hstp_trans_main.prx start=0x0005c658 end=0x0005c688 symbol=FUN_0005c658 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the source object is a parameter again (this is the camera's copy constructor), with the type of hst/view_camera.h; exact match verified; names and types await human review. */
#include "hst/view_camera.h"

extern ViewCamera *FUN_0005c700(ViewCamera *self, const ViewCamera *src);

/* Copy constructor: no tables yet, then the assignment. */
ViewCamera *FUN_0005c658(ViewCamera *self, const ViewCamera *src)
{
  self->tableA = 0;
  self->tableB = 0;
  FUN_0005c700(self, src);
  return self;
}
