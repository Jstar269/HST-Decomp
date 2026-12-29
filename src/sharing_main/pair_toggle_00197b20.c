/* HSTMATCH module=hstp_trans_main.prx start=0x00197b20 end=0x00197bdc symbol=FUN_00197b20 lang=c99 */
/* Clone of src/eboot/pair_toggle_0018b3d4.c (hstclone.py tag c43): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the phase and the high input byte; corrected by an AI agent (Claude Code, claude-opus-5-6): read the flag byte of the input state as a byte and index the items; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#define PHASE_IDLE 4 /* value of the phase counter (at +0x54) in which nothing is updated */

extern char DAT_003881c4[];
extern char DAT_003881dc[];
extern char DAT_00388237[];
extern void FUN_00105470();
extern int FUN_00108124();
extern void FUN_00108aec();
extern int FUN_00109304();

/* Looks up two named items below the screen's node and shows or hides both from one flag byte of the input state. */
void FUN_00197b20(PhaseScreen *screen)
{
  int node;
  int j;
  int items [2];

  if (screen->phase != PHASE_IDLE) {
    node = FUN_00109304(screen,DAT_003881c4,0);
    items[0] = FUN_00108124(node,DAT_003881dc);
    node = FUN_00109304(screen,DAT_003881c4,0);
    items[1] = FUN_00108124(node,(DAT_00388237 + 1));
    for (j = 0; j < 2; j++) {
      FUN_00105470(items[j],(screen->unk6f != 0) ^ 1);
    }
    FUN_00108aec(screen);
  }
}
