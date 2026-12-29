/* HSTMATCH module=hstp_trans_main.prx start=0x001f52f8 end=0x001f5300 symbol=FUN_001f52f8 lang=c99 */
/* Clone of src/eboot/FUN_001e70e0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_0022d170(struct ResultPart *part);

void FUN_001f52f8(ResultScene *self)
{
  FUN_0022d170(self->part1d64);
}
