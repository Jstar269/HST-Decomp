/* HSTMATCH module=EBOOT.BIN start=0x001e84c8 end=0x001e84d4 symbol=FUN_001e84c8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

#define PULSE_FRAMES 15

void FUN_001e84c8(ResultScene *self)
{
  self->pulseA = PULSE_FRAMES;
}
