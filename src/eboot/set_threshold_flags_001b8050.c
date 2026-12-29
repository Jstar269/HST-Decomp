/* HSTMATCH module=EBOOT.BIN start=0x001b8050 end=0x001b8224 symbol=FUN_001b8050 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s512a) corrected by an AI agent (Codex, gpt-6.3-astra): index the shared low and high threshold arrays; corrected by an AI agent (Claude Code, claude-opus-5-6): the parameter is the flag object and the word at 0x148 of the player its slot number; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/types.h"
#include "hst/threshold_flags.h"

enum {
  GAME_MODE_A = 4,           /* modes in which the gauge flags are tracked */
  GAME_MODE_B = 5,
  GAME_MODE_C = 7,
  SOUND_LOW = 0x4c,          /* sound played when the low limit is first reached */
  SOUND_HIGH = 0x4d          /* sound played when the high limit is first reached */
};

extern CharaScene *DAT_003386b0;
extern float DAT_00341314;
extern char DAT_0034179c;
extern ThresholdPlayer *FUN_0008882c(CharaScene *);
extern int FUN_00093838(int);
extern int FUN_001b1c44(char *, int);
extern void FUN_001b2240(char *, int *, int, float, float, float, float, int, int, int);
extern void FUN_001b86f8(ThresholdFlags *);

/* Updates the low/high threshold flag of the current player from the gauge ratio, playing a sound on each rising edge. */
void FUN_001b8050(ThresholdFlags *self)
{
  CharaScene *g = DAT_003386b0;
  int m = g->mode;
  if (m != GAME_MODE_A && m != GAME_MODE_C && m != GAME_MODE_B) {
    FUN_001b86f8(self);
  } else {
    ThresholdPlayer *p = FUN_0008882c(g);
    if (p != 0) {
      int slot = p->slot;
      float ratio = (float)p->gauge / DAT_00341314;
      u8 low = ratio >= 0.2f;
      u8 high = ratio >= 1.0f;
      int sound_a;
      int sound_b;
      if (low && self->low[slot] == 0) {
        sound_a = FUN_001b1c44(&DAT_0034179c, SOUND_LOW);
        FUN_001b2240(&DAT_0034179c, &sound_a, FUN_00093838(p->sound_pos), 1.0f, 1.0f, 30.0f, 75.0f, 0, 0, 0);
      }
      if (high && self->high[slot] == 0) {
        sound_b = FUN_001b1c44(&DAT_0034179c, SOUND_HIGH);
        FUN_001b2240(&DAT_0034179c, &sound_b, FUN_00093838(p->sound_pos), 1.0f, 1.0f, 30.0f, 75.0f, 0, 0, 0);
      }
      self->low[slot] = low;
      self->high[slot] = high;
    }
  }
}
