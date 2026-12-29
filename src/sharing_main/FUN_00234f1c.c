/* HSTMATCH module=hstp_trans_main.prx start=0x00234f1c end=0x00234f28 symbol=FUN_00234f1c lang=c99 */
/* Clone of src/eboot/FUN_002259a8.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the screen data word; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u32 FUN_00234f1c(ScreenOwner *self)
{
  return self->data->unk2c;
}
