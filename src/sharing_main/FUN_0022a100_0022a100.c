/* HSTMATCH module=hstp_trans_main.prx start=0x0022a100 end=0x0022a154 symbol=FUN_0022a100 lang=c99 rodata=0x002d9e80 */
/* Clone of src/eboot/FUN_0021ab8c_0021ab8c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a2/v0r) corrected by an AI agent: the item table is read as menu->item[menu->cursor], which emits the retail index-first address addition; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/selection_menu.h"

/* Item value of the selected slot while the state is one of the listed ones, otherwise -1. */
u32 FUN_0022a100(SelectionState *self)
{
  bool listed;
  u32 result;
  
  listed = false;
  switch(self->state) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 8:
  case 9:
  case 10:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    listed = true;
  }
  if (listed) {
    result = self->menu->item[self->menu->cursor];
  }
  else {
    result = 0xffffffff;
  }
  return result;
}
