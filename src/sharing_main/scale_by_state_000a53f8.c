/* HSTMATCH module=hstp_trans_main.prx start=0x000a53f8 end=0x000a54fc symbol=FUN_000a53f8 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared player type, and the player is passed on to its record getter; exact match verified; names and types await human review. */
/* Ghidra pseudocode (via the EBOOT twin src/eboot/scale_by_state_000a2cb4.c, no hstgen tag) corrected by an AI agent: twin source with Sharing addresses and the debug-build default ASSERT(false) (Player.cpp line 6693) as a real assert; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

extern float DAT_003ea508;
extern float DAT_003ea50c[];
extern int FUN_000b6e80(CharaPlayer *self);
extern float FUN_001703f0(int record, short *chara);
extern const char DAT_0037a6cc[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0037a704[];   /* "Player.cpp" */
extern const char DAT_0037a8b8[];   /* "false" */
extern void FUN_00097e3c();

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line); for (;;) {} } } while (0)

/* The player's stat 2 as a factor, times the percentage of the unk440 level and of the unk444 kind. */
float FUN_000a53f8(CharaPlayer *self)
{
  float scale = 0.01f * FUN_001703f0(FUN_000b6e80(self), self->chara);
  if (0 < self->unk440) {
    scale = scale * (0.01f * DAT_003ea50c[self->unk440]);
  }
  switch (self->unk444) {
  case 0:
    scale = 0.0f;
    break;
  case 1:
    scale = scale * (0.01f * DAT_003ea50c[0]);
    break;
  case 2:
    scale = scale * (0.01f * DAT_003ea508);
    break;
  case 3:
    break;
  case 4:
    break;
  default:
    HST_ASSERT(0, DAT_0037a8b8, 6693);
  }
  return scale;
}
