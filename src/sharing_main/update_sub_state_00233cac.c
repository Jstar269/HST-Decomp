/* HSTMATCH module=hstp_trans_main.prx start=0x00233cac end=0x00233da4 symbol=FUN_00233cac lang=c99 */
/* Clone of src/eboot/update_sub_state_00224738.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/page_menu.h"

extern void FUN_00105470(void *, int);
extern void FUN_0011988c(void *, void *, int);
extern void *FUN_0020d1e0(int, int, int);

/* Highlight entry `selected`: each entry's four child nodes get flags (0, 1, 0, 1) for the chosen entry and the
   opposite pattern (1, 0, 1, 0) for the others; then refresh the optional helper object. */
void FUN_00233cac(PageMenu *menu, int selected)
{
    int i;

    for (i = 0; i < menu->count; i++) {
        if (i == selected) {
            FUN_00105470(menu->node[i * 4 + 1], 0);
            FUN_00105470(menu->node[i * 4 + 2], 1);
            FUN_00105470(menu->node[i * 4 + 3], 0);
            FUN_00105470(menu->node[i * 4 + 4], 1);
        } else {
            FUN_00105470(menu->node[i * 4 + 1], 1);
            FUN_00105470(menu->node[i * 4 + 2], 0);
            FUN_00105470(menu->node[i * 4 + 3], 1);
            FUN_00105470(menu->node[i * 4 + 4], 0);
        }
    }

    if (menu->hook != 0) {
        void *res = FUN_0020d1e0(18, 32, menu->cursor);
        FUN_0011988c(menu->hook, res, 0);
    }
}
