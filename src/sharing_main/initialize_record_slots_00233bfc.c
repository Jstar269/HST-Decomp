/* HSTMATCH module=hstp_trans_main.prx start=0x00233bfc end=0x00233cac symbol=FUN_00233bfc lang=c99 */
/* Clone of src/eboot/initialize_record_slots_00224688.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/page_menu.h"

extern void FUN_00233cac();
extern void FUN_00233da4();

/* Reset the menu: select entry 0, clear both value-block sets, then seed the first block of each set. */
void FUN_00233bfc(PageMenu *menu)
{
  int i;

  menu->cursor = 0;
  menu->count = PAGE_MENU_ENTRIES;
  FUN_00233cac(menu,menu->cursor);
  menu->unk118 = 0;
  for (i = 0; i < PAGE_MENU_ENTRIES * PAGE_MENU_BLOCK_WORDS; i++) {
    menu->block[0][0][i] = 0.0f;
    menu->block[1][0][i] = 0.0f;
  }
  menu->block[0][0][0] = 50.0f;
  menu->block[1][0][0] = 50.0f;
  menu->block[0][0][1] = 240.0f;
  menu->block[1][0][1] = 50.0f;
  FUN_00233da4(menu);
}
