/* HSTMATCH module=hstp_trans_main.prx start=0x000ab204 end=0x000ab274 symbol=FUN_000ab204 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (Sharing twin of EBOOT 0x000a8810); exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

extern PlayerRangeParam *FUN_000b6e80(void *);

int FUN_000ab204(void *self, const Float4 *pos)
{
  float limit = -(0.01f * FUN_000b6e80(self)->range24);
  if (pos->y > limit && pos->y < 0.0f) {
    return 1;
  }
  return 0;
}
