/* HSTMATCH module=hstp_trans_main.prx start=0x000e3144 end=0x000e31a0 symbol=FUN_000e3144 lang=c99 */
/* Clone of src/eboot/round_half_000def58.c (hstclone.py tag lnmc): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): returns per case, one condition for both sides; exact match verified; names and types await human review. */
extern unsigned char DAT_003e1e88;
#include "hst/types.h"
#include "hst/rule_obj.h"
/* With the global flag set: whether side 1 has any games. Otherwise: true once either side's set count reaches half of numSets (rounded up). */
bool FUN_000e3144(RuleObj *self) {
  int half;
  if (DAT_003e1e88 != 0)
    return self->games[1] > 0;
  half = (self->numSets + 1) / 2;
  if (self->sets[0] >= half || self->sets[1] >= half)
    return 1;
  return 0;
}
