/* HSTMATCH module=hstp_trans_main.prx start=0x001fd6dc end=0x001fd6e8 symbol=FUN_001fd6dc lang=c99 */
/* Clone of src/eboot/FUN_001ef2e0.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): use PrizeScreen and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/prize_screen.h"

u32 FUN_001fd6dc(PrizeScreen *self)
{
  return (u32)self->inner->unk90;
}
