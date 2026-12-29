/* HSTMATCH module=EBOOT.BIN start=0x0018b3d4 end=0x0018b490 symbol=FUN_0018b3d4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a2); corrected by an AI agent (Codex, gpt-6.3-astra): use the phase and the high input byte; corrected by an AI agent (Claude Code, claude-opus-5-6): read the flag byte of the input state as a byte and index the items; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#define PHASE_IDLE 4 /* value of the phase counter (at +0x54) in which nothing is updated */

extern char DAT_002e0b44[];
extern char DAT_002e0b5c[];
extern char DAT_002e0bb7[];
extern void FUN_000ffb3c();
extern int FUN_001026b8();
extern void FUN_001031e8();
extern int FUN_001039d8();

/* Looks up two named items below the screen's node and shows or hides both from one flag byte of the input state. */
void FUN_0018b3d4(PhaseScreen *screen)
{
  int node;
  int j;
  int items [2];

  if (screen->phase != PHASE_IDLE) {
    node = FUN_001039d8(screen,DAT_002e0b44,0);
    items[0] = FUN_001026b8(node,DAT_002e0b5c);
    node = FUN_001039d8(screen,DAT_002e0b44,0);
    items[1] = FUN_001026b8(node,(DAT_002e0bb7 + 1));
    for (j = 0; j < 2; j++) {
      FUN_000ffb3c(items[j],(screen->unk6f != 0) ^ 1);
    }
    FUN_001031e8(screen);
  }
}
