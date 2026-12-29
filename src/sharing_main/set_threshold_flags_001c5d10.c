/* HSTMATCH module=hstp_trans_main.prx start=0x001c5d10 end=0x001c5ee4 symbol=FUN_001c5d10 lang=c99 */
/* Reconstruction by an AI agent (port of src/eboot/set_threshold_flags_001b8050.c, its twin: addresses substituted by try/twins-20261026/port.py; no other change); corrected by an AI agent (Codex, gpt-6.3-astra): index the shared low and high threshold arrays; corrected by an AI agent (Claude Code, claude-opus-5-6): the parameter is the flag object and the word at 0x148 of the player its slot number; exact match verified; names and types await human review. */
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

extern CharaScene *DAT_003e19f0;
extern float DAT_003ea654;
extern char DAT_003eaad8;
extern ThresholdPlayer *FUN_00089f84(CharaScene *);
extern int FUN_0009575c(int);
extern int FUN_001bfc3c(char *, int);
extern void FUN_001c02d4(char *, int *, int, float, float, float, float, int, int, int);
extern void FUN_001c63e4(ThresholdFlags *);

/* Updates the low/high threshold flag of the current player from the gauge ratio, playing a sound on each rising edge. */
void FUN_001c5d10(ThresholdFlags *self)
{
  CharaScene *g = DAT_003e19f0;
  int m = g->mode;
  if (m != GAME_MODE_A && m != GAME_MODE_C && m != GAME_MODE_B) {
    FUN_001c63e4(self);
  } else {
    ThresholdPlayer *p = FUN_00089f84(g);
    if (p != 0) {
      int slot = p->slot;
      float ratio = (float)p->gauge / DAT_003ea654;
      u8 low = ratio >= 0.2f;
      u8 high = ratio >= 1.0f;
      int sound_a;
      int sound_b;
      if (low && self->low[slot] == 0) {
        sound_a = FUN_001bfc3c(&DAT_003eaad8, SOUND_LOW);
        FUN_001c02d4(&DAT_003eaad8, &sound_a, FUN_0009575c(p->sound_pos), 1.0f, 1.0f, 30.0f, 75.0f, 0, 0, 0);
      }
      if (high && self->high[slot] == 0) {
        sound_b = FUN_001bfc3c(&DAT_003eaad8, SOUND_HIGH);
        FUN_001c02d4(&DAT_003eaad8, &sound_b, FUN_0009575c(p->sound_pos), 1.0f, 1.0f, 30.0f, 75.0f, 0, 0, 0);
      }
      self->low[slot] = low;
      self->high[slot] = high;
    }
  }
}
