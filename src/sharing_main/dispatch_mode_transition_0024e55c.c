/* HSTMATCH module=hstp_trans_main.prx start=0x0024e55c end=0x0024e600 symbol=FUN_0024e55c lang=c99 */
/* Clone of src/eboot/dispatch_mode_transition_0023e3c4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: inverted if/else to if (step > 0); readability pass; exact match verified; names and types await human review. */

#include "hst/types.h"
#include "hst/mode_host.h"

extern void FUN_002265f0(void *, int, int, u32);
extern void FUN_00226630(void *, int);
extern void FUN_0024e004(void *, int, int);

/* Starts a transition on the host's control record; the sign of step picks the variant (0 for positive, 1 otherwise). */
void FUN_0024e55c(ModeHost *host, int step, u32 arg)
{
  if (step > 0) {
    FUN_00226630(host->ctl, 0);
    FUN_0024e004(host, 1, -1);
    FUN_002265f0(host->ctl, 0, step, arg);
  }
  else {
    FUN_00226630(host->ctl, 1);
    FUN_0024e004(host, 1, 0);
    FUN_002265f0(host->ctl, 1, step, arg);
  }
}
