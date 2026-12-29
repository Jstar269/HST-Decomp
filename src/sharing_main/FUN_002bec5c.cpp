/* HSTMATCH module=hstp_trans_main.prx start=0x002bec5c end=0x002bec6c symbol=FUN_002bec5c lang=c++ */
/* Clone of src/eboot/FUN_002af31c.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the history header; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" int FUN_002bec5c(const History *self)
{
  return self->matchCount;
}
