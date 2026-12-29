/* HSTMATCH module=hstp_trans_main.prx start=0x0028a488 end=0x0028a4f0 symbol=FUN_0028a488 lang=c99 */
/* Clone of src/eboot/lookup_002791a4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: grouped valid switch cases around the shared table lookup; readability pass; exact match verified; names and types await human review. */
#include "hst/mode_menu.h"

#define CURSOR_NONE 4 /* GetCursor result for an invalid mode */

extern char DAT_003a7310[]; /* "Error, GetCursor(%d)\n" */
extern void FUN_00280834();

/* Cursor of `mode` (1..4) minus CURSOR_NONE. */
int FUN_0028a488(ModeMenu *self, int mode)
{
  int value;
  switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4: {
      value = self->cursor[mode - 1];
      break;
    }
    default:
      FUN_00280834(DAT_003a7310);
      value = CURSOR_NONE;
      break;
  }
  return value - CURSOR_NONE;
}
