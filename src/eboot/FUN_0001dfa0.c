/* HSTMATCH module=EBOOT.BIN start=0x0001dfa0 end=0x0001dfe8 symbol=FUN_0001dfa0 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): updated the pad enable byte and reset the channels or mask; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

extern void FUN_0001dd58(PadState *);

void FUN_0001dfa0(PadState *pad, int value, int skip_reset)
{
  if ((unsigned char)value == (unsigned char)pad->enabled) return;
  pad->enabled = value;
  if (skip_reset == 0) {
    if (value == 0) {
      FUN_0001dd58(pad);
    } else {
      pad->mask = 0xffff;
    }
  }
}
