/* HSTMATCH module=hstp_trans_main.prx start=0x00056314 end=0x00056344 symbol=FUN_00056314 lang=c99 */
/* Clone of src/eboot/scale_by_getter_00055768.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/model.h"

extern float FUN_00054f10(ModelResource *resource);

float FUN_00056314(Model *self)
{
  return self->scale * FUN_00054f10(self->resource);
}
