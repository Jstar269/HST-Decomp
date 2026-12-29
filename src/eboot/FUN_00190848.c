/* HSTMATCH module=EBOOT.BIN start=0x00190848 end=0x00190880 symbol=FUN_00190848 lang=c99 */
/* Clone of src/sharing_main/FUN_0019d058.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): release and clear the menu buffer; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

extern void FUN_000009e4();

void FUN_00190848(MenuDataOwner *self)
{
  MenuData *data;

  data = self->data;
  if (data->buffer != 0) {
    FUN_000009e4(data->buffer);
    data->buffer = 0;
  }
}
