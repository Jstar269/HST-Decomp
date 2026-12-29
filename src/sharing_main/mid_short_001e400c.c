/* HSTMATCH module=hstp_trans_main.prx start=0x001e400c end=0x001e4030 symbol=FUN_001e400c lang=c99 */
/* Clone of src/eboot/mid_short_001d621c.c (hstclone.py tag dsn8b) corrected by an AI agent (Codex, gpt-6.3-astra): computed the signed y midpoint of a sprite rectangle; exact match verified; names and types await human review. */
#include "hst/sprite_quad.h"

int FUN_001e400c(const SpriteQuad *rect)
{
  int sum = rect->y0 + rect->y1;
  return (short)(sum / 2);
}
