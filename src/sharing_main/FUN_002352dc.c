/* HSTMATCH module=hstp_trans_main.prx start=0x002352dc end=0x002352e8 symbol=FUN_002352dc lang=c99 */
/* Clone of src/eboot/FUN_00225d68.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): forward the screen data word; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

extern void FUN_00233178();

void FUN_002352dc(ScreenOwner *self)
{
  FUN_00233178(self->data->unk20);
}
