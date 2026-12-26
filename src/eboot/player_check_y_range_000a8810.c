/* HSTMATCH module=EBOOT.BIN start=0x000a8810 end=0x000a8880 symbol=FUN_000a8810 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

extern PlayerRangeParam *FUN_000b3c68(void *);

int FUN_000a8810(void *self, const Float4 *pos)
{
  float limit = -(0.01f * FUN_000b3c68(self)->range24);
  if (pos->y > limit && pos->y < 0.0f) {
    return 1;
  }
  return 0;
}
