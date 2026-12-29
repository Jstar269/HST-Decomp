/* HSTMATCH module=hstp_trans_main.prx start=0x001d4320 end=0x001d4390 symbol=FUN_001d4320 lang=c99 */
/* Clone of src/eboot/conditional_state_reset_001c5f54.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: passed the named module address and two state values to the helper; readability pass; exact match verified; names and types await human review. */
#include "hst/phase_obj.h"

enum { PHASE_RESET = 2 };

extern int DAT_00392328;
extern void FUN_001c04c4();
extern void FUN_001d56bc(PhaseObj *,int,int);
extern int DAT_003eaad8;

/* Once the timer passes the limit: runs the helper (when both stored values are valid) and resets the phase and timer. */
void FUN_001d4320(PhaseObj *obj)
{
  if (DAT_00392328 < obj->timer) {
    FUN_001c04c4(&DAT_003eaad8);
    int first = obj->unkd4;
    if (first >= 0) {
      int second = obj->unkd8;
      if (second >= 0) {
        FUN_001d56bc(obj,first,second);
      }
    }
    obj->state = PHASE_RESET;
    obj->timer = 0;
  }
  return;
}
