/* HSTMATCH module=hstp_trans_main.prx start=0x002b4e10 end=0x002b4f7c symbol=FUN_002b4e10 lang=c99 */
/* Clone of src/eboot/select_mode_002a5680.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0c) corrected by an AI agent: readability pass, switch structure for mode dispatch, loop predicate variable; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { CHOICE_COUNT = 4 };

typedef struct ChoiceScreen {
    char pad00[0x78];
    u32 off_item[CHOICE_COUNT];     /* 0x78 shown while the choice is not selected */
    u32 on_item[CHOICE_COUNT];      /* 0x88 shown while the choice is selected */
    char pad98[0xd4 - 0x98];
    u32 unkd4;                      /* 0xd4 */
} ChoiceScreen;

extern u32 DAT_003f46a0;
extern void FUN_00105470(u32, int);
extern void FUN_00111aa4(u32, int, int);
extern void FUN_0011988c(u32, u32, int);
extern void * FUN_0020d1e0(int, int, int);
extern void FUN_002b4f7c(ChoiceScreen *, int, int);

/* Shows the selected choice's item (hides the others), refreshes the screen and sets the matching text. */
void FUN_002b4e10(ChoiceScreen *self, int selected)
{
    int i;
    int eq;

    for (i = 0; i < CHOICE_COUNT; i++) {
        eq = i == selected;
        FUN_00105470(self->off_item[i], !eq);
        FUN_00105470(self->on_item[i], eq);
    }
    FUN_002b4f7c(self, selected, 0);
    FUN_00111aa4(self->unkd4, selected, 0);
    switch (selected) {
    case 0:
        FUN_0011988c(DAT_003f46a0, (u32)FUN_0020d1e0(18, 49, 13), 0);
        break;
    case 1:
        FUN_0011988c(DAT_003f46a0, (u32)FUN_0020d1e0(18, 49, 14), 0);
        break;
    case 2:
        FUN_0011988c(DAT_003f46a0, (u32)FUN_0020d1e0(18, 49, 17), 0);
        break;
    case 3:
        FUN_0011988c(DAT_003f46a0, (u32)FUN_0020d1e0(18, 49, 18), 0);
        break;
    }
}
