/* HSTMATCH module=hstp_trans_main.prx start=0x002be950 end=0x002be958 symbol=FUN_002be950 lang=c++ */
/* Clone of src/eboot/FUN_002af0cc.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the history header; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" int FUN_002be950(const History *self)
{
  return self->wins;
}
