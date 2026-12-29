/* HSTMATCH module=hstp_trans_main.prx start=0x001e4030 end=0x001e4054 symbol=FUN_001e4030 lang=c99 */
/* Clone of src/eboot/mid_short_001d6240.c (hstclone.py tag dsn8b) corrected by an AI agent (Codex, gpt-6.3-astra): computed the signed x midpoint of a sprite rectangle; exact match verified; names and types await human review. */
#include "hst/sprite_quad.h"

int FUN_001e4030(const SpriteQuad *rect)
{
  int sum = rect->x0 + rect->x1;
  return (short)(sum / 2);
}
