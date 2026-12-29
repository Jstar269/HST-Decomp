/* HSTMATCH module=hstp_trans_main.prx start=0x002bea98 end=0x002beaa0 symbol=FUN_002bea98 lang=c++ */
/* Clone of src/eboot/FUN_002af214.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the history header; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" int FUN_002bea98(const History *self)
{
  return self->row;
}
