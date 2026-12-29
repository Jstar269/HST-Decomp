/* HSTMATCH module=EBOOT.BIN start=0x001156ac end=0x001156d4 symbol=FUN_001156ac lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect state fields; exact match verified; names and types await human review. */
#include "hst/option_panel.h"


typedef struct {
  char pad00[0x58];
  CursorWidget **state;
  char pad5c[0xc];
  int unk68;
} Owner;

int FUN_001156ac(Owner *self)
{
  if (self->unk68 != 1)
    return 0;
  return (*self->state)->unkea;
}
