/* HSTMATCH module=EBOOT.BIN start=0x000a2cb4 end=0x000a2d90 symbol=FUN_000a2cb4 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared player type, and the player is passed on to its record getter; exact match verified; names and types await human review. */
/* Ghidra pseudocode (a generated draft, no hstgen tag) corrected by an AI agent: float constant first in the products, the lookup table typed float[] so the index scales once, the if/else chain rewritten as a switch with cases in source order (the compare chain then tests them in reverse), per-case products parenthesised; readability pass; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

extern float DAT_003411c8;
extern float DAT_003411cc[];
extern int FUN_000b3c68(CharaPlayer *self);
extern float FUN_00163d68(int record, short *chara);

/* The player's stat 2 as a factor, times the percentage of the unk440 level and of the unk444 kind. */
float FUN_000a2cb4(CharaPlayer *self)
{
  float scale = 0.01f * FUN_00163d68(FUN_000b3c68(self), self->chara);
  if (0 < self->unk440) {
    scale = scale * (0.01f * DAT_003411cc[self->unk440]);
  }
  switch (self->unk444) {
  case 0:
    scale = 0.0f;
    break;
  case 1:
    scale = scale * (0.01f * DAT_003411cc[0]);
    break;
  case 2:
    scale = scale * (0.01f * DAT_003411c8);
    break;
  case 3:
    break;
  case 4:
    break;
  }
  return scale;
}
