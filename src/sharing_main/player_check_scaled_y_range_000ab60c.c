/* HSTMATCH module=hstp_trans_main.prx start=0x000ab60c end=0x000ab68c symbol=FUN_000ab60c lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Sharing twin of EBOOT 0x000a8c18); exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

extern PlayerRangeParam *FUN_000b6e80(void *);
extern float DAT_003ea53c;

int FUN_000ab60c(void *self, const Float4 *pos)
{
  float base = -(0.01f * FUN_000b6e80(self)->range24);
  float limit = (0.01f * DAT_003ea53c) * base;
  if (pos->y > limit && pos->y < 0.0f) {
    return 1;
  }
  return 0;
}
