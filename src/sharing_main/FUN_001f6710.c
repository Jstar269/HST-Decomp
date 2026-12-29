/* HSTMATCH module=hstp_trans_main.prx start=0x001f6710 end=0x001f671c symbol=FUN_001f6710 lang=c99 */
/* Clone of src/eboot/FUN_001e84c8.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

#define PULSE_FRAMES 15

void FUN_001f6710(ResultScene *self)
{
  self->pulseA = PULSE_FRAMES;
}
