/* HSTMATCH module=EBOOT.BIN start=0x0005eff8 end=0x0005f030 symbol=FUN_0005eff8 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): read MotionModel values after checking both bounds; exact match verified; names and types await human review. */
#include "hst/model.h"

int FUN_0005eff8(MotionModel *self, int index)
{
  if (index >= 0) {
    if ((unsigned)index < self->count) {
      return self->values[index];
    }
  }
  return 0;
}
