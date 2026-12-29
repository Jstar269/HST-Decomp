/* HSTMATCH module=hstp_trans_main.prx start=0x001d50d4 end=0x001d511c symbol=FUN_001d50d4 lang=c99 */
/* Clone of src/eboot/check_001c6cac.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: return condition variable directly and negate equality !(x == 1); readability pass; exact match verified; names and types await human review. */
#include "hst/gimmick_mgr.h"

int FUN_001d50d4(GimmickMgr *mgr)
{
  GimmickState *state = mgr->state;
  int cond = state->unk6c >= 0;
  if (!cond) {
    cond = state->kind == 2;
  }
  if (cond) {
    cond = !(state->sub->unk54 == 1);
  }
  return cond;
}
