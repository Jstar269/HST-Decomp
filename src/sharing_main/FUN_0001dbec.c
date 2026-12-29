/* HSTMATCH module=hstp_trans_main.prx start=0x0001dbec end=0x0001dc34 symbol=FUN_0001dbec lang=c99 */
/* Clone of src/eboot/FUN_0001dfa0.c (hstclone.py tag c24op1b) corrected by an AI agent (Codex, gpt-6.3-astra): updated the pad enable byte and reset the channels or mask; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

extern void FUN_0001d9a4(PadState *);

void FUN_0001dbec(PadState *pad, int value, int skip_reset)
{
  if ((unsigned char)value == (unsigned char)pad->enabled) return;
  pad->enabled = value;
  if (skip_reset == 0) {
    if (value == 0) {
      FUN_0001d9a4(pad);
    } else {
      pad->mask = 0xffff;
    }
  }
}
