/* HSTMATCH module=hstp_trans_main.prx start=0x0019d058 end=0x0019d090 symbol=FUN_0019d058 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): release and clear the menu buffer; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

extern void FUN_000009e4();

void FUN_0019d058(MenuDataOwner *self)
{
  MenuData *data;

  data = self->data;
  if (data->buffer != 0) {
    FUN_000009e4(data->buffer);
    data->buffer = 0;
  }
}
