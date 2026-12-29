/* HSTMATCH module=hstp_trans_main.prx start=0x001205f0 end=0x00120618 symbol=FUN_001205f0 lang=c99 */
/* Clone of src/eboot/field_dc_001156d4.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect state fields; exact match verified; names and types await human review. */
#include "hst/option_panel.h"


typedef struct {
  char pad00[0x58];
  CursorWidget **state;
  char pad5c[0xc];
  int unk68;
} Owner;

int FUN_001205f0(Owner *self)
{
  if (self->unk68 != 1)
    return 0;
  return (*self->state)->selected;
}
