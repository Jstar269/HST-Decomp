/* HSTMATCH module=EBOOT.BIN start=0x001d6240 end=0x001d6264 symbol=FUN_001d6240 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): computed the signed x midpoint of a sprite rectangle; exact match verified; names and types await human review. */
#include "hst/sprite_quad.h"

int FUN_001d6240(const SpriteQuad *rect)
{
  int sum = rect->x0 + rect->x1;
  return (short)(sum / 2);
}
