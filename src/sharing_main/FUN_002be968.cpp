/* HSTMATCH module=hstp_trans_main.prx start=0x002be968 end=0x002be970 symbol=FUN_002be968 lang=c++ */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the history header; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" int FUN_002be968(const History *self)
{
  return self->opponents;
}
