/* HSTMATCH module=hstp_trans_main.prx start=0x001e5e00 end=0x001e5e18 symbol=FUN_001e5e00 lang=c++ */
/* Clone of src/eboot/FUN_001d8054.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the wheel comes from its shared header; exact match verified; names and types await human review. */
#include "hst/wheel_slots.h"

/* Part of a turn that belongs to one entry of the wheel. */
extern "C" float FUN_001e5e00(Wheel *self)
{
  return 6.0f / (float)self->count;
}
