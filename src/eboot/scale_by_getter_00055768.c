/* HSTMATCH module=EBOOT.BIN start=0x00055768 end=0x00055798 symbol=FUN_00055768 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types; exact match verified; names and types await human review. */
#include "hst/model.h"

extern float FUN_000543c4(ModelResource *resource);

float FUN_00055768(Model *self)
{
  return self->scale * FUN_000543c4(self->resource);
}
