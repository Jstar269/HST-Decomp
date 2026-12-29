/* HSTMATCH module=EBOOT.BIN start=0x002b0704 end=0x002b07c4 symbol=FUN_002b0704 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Codex, gpt-6.3-astra): share channel bounds and the saved sub-object value; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

extern void FUN_0010b6d4(void *, int, int);
extern void FUN_0010b8cc();

/* Counts how many of the STEP_COUNT thresholds above the channel's start index are below its limit, updates level, refreshes the sub-object. */
void FUN_002b0704(ChannelOwner *self,u32 arg)
{
  int ch;
  int *limitp;
  int i;
  int idx;
  int count;
  int current;
  int expected;

  ch = self->channel;
  limitp = &self->limit[ch];
  count = 0;
  i = 0;
  idx = self->start[ch] << 1;
  do {
    if (idx < *limitp) {
      count = count + 1;
    }
    i = i + 1;
    idx = idx + 1;
  } while (i < STEP_COUNT);
  current = self->level;
  expected = count - 1;
  if (current != expected) {
    FUN_0010b6d4(self->sub,0,expected);
    self->level = count + -1;
  }
  FUN_0010b8cc(self->sub,arg,0);
  self->saved[self->channel] = self->sub->unkdc;
}
