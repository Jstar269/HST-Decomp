/* HSTMATCH module=EBOOT.BIN start=0x000a8c18 end=0x000a8c98 symbol=FUN_000a8c18 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

extern PlayerRangeParam *FUN_000b3c68(void *);
extern float DAT_003411fc;

int FUN_000a8c18(void *self, const Float4 *pos)
{
  float base = -(0.01f * FUN_000b3c68(self)->range24);
  float limit = (0.01f * DAT_003411fc) * base;
  if (pos->y > limit && pos->y < 0.0f) {
    return 1;
  }
  return 0;
}
