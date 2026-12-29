/* HSTMATCH module=hstp_trans_main.prx start=0x0011e940 end=0x0011e950 symbol=FUN_0011e940 lang=c99 */
/* Clone of src/eboot/FUN_00114168.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): set the state target flag; exact match verified; names and types await human review. */
#include "hst/state_host.h"

#include "hst/types.h"

extern void FUN_0011e968();

void FUN_0011e940(StateHost *self)
{
  self->target->unk90a = 1;
  FUN_0011e968();
}
