/* HSTMATCH module=hstp_trans_main.prx start=0x0005fde8 end=0x0005fe20 symbol=FUN_0005fde8 lang=c99 */
/* Clone of src/eboot/array_at_0005eff8.c (hstclone.py tag dsn8b) corrected by an AI agent (Codex, gpt-6.3-astra): read MotionModel values after checking both bounds; exact match verified; names and types await human review. */
#include "hst/model.h"

int FUN_0005fde8(MotionModel *self, int index)
{
  if (index >= 0) {
    if ((unsigned)index < self->count) {
      return self->values[index];
    }
  }
  return 0;
}
