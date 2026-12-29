/* HSTMATCH module=hstp_trans_main.prx start=0x0023568c end=0x0023569c symbol=FUN_0023568c lang=c99 */
/* Clone of src/eboot/FUN_00226118.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): follow the screen data link; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u32 FUN_0023568c(ScreenOwner *self)
{
  return self->data->link->unk90;
}
