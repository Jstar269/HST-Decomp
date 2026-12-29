/* HSTMATCH module=EBOOT.BIN start=0x0016442c end=0x00164474 symbol=FUN_0016442c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/stat_curve.h"

extern float DAT_003414d4[]; /* percent scale per level */

struct Unk_0016442c {
    char pad0[0x30];
    float unk30;
};
/* Scale the value at +0x30 by the percent for level 1 or 2; other levels leave it unchanged. */
float FUN_0016442c(struct Unk_0016442c *self, int level)
{
  unsigned m = level - 1;
  float f = self->unk30;

  if ((int)m >= 0 && m < STAT_LEVEL_COUNT)
    f = f * (DAT_003414d4[m] * 0.01f);
  return f;
}
