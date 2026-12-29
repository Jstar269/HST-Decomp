/* HSTMATCH module=EBOOT.BIN start=0x001d621c end=0x001d6240 symbol=FUN_001d621c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): computed the signed y midpoint of a sprite rectangle; exact match verified; names and types await human review. */
#include "hst/sprite_quad.h"

int FUN_001d621c(const SpriteQuad *rect)
{
  int sum = rect->y0 + rect->y1;
  return (short)(sum / 2);
}
