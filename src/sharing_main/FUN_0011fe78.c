/* HSTMATCH module=hstp_trans_main.prx start=0x0011fe78 end=0x0011fe84 symbol=FUN_0011fe78 lang=c99 */
/* Clone of src/eboot/FUN_00115088.c (hstclone.py tag x2) corrected by an AI agent (Codex, gpt-6.3-astra): use StateHost and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/state_host.h"

extern void FUN_0011e968();

void FUN_0011fe78(StateHost *self)
{
  self->target->unk90a = 0;
  FUN_0011e968();
}
