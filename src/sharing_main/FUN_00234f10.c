/* HSTMATCH module=hstp_trans_main.prx start=0x00234f10 end=0x00234f1c symbol=FUN_00234f10 lang=c99 */
/* Clone of src/eboot/FUN_0022599c.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): use ModeObj and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_parts.h"

u32 FUN_00234f10(ModeObj *self)
{
  return (u32)self->parts->part28;
}
