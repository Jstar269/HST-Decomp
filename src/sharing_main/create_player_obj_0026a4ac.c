/* HSTMATCH module=hstp_trans_main.prx start=0x0026a4ac end=0x0026a598 symbol=FUN_0026a4ac lang=c99 */
/* Clone of src/eboot/create_player_obj_00259ffc.c (hstclone.py tag u6fr1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent: reconstructed player string branch, decrement condition, and if ((puVar2 = alloc())) pattern; exact match verified; names and types await human review. */

#include "hst/types.h"

extern u8 DAT_002cc260;
extern u8 DAT_003b0a68;
extern char DAT_002dad94[];
extern char DAT_002dada0[];
extern void *FUN_00000bcc(int);
extern int FUN_00014934(int, const char *);
extern u32 FUN_00056cac(void *);
extern u32 *FUN_001016c0(void *, void *);
extern u32 *FUN_00101748(void *, void *);
extern u32 *FUN_001017dc(void *);

u32 *FUN_0026a4ac(int param_1, int param_2, char *param_3)
{
    const char *str;
    if (*(unsigned char *)(param_1 + 0x644) != '\0') {
        str = DAT_002dada0;
    } else {
        str = DAT_002dad94;
    }

    if (FUN_00014934(param_2, str) == 0) {
        int val = *(int *)(param_1 + 0x648);
        *(int *)(param_1 + 0x648) = val - 1;
        *param_3 = 0 < val;
    } else {
        *param_3 = 0;
    }

    u32 *puVar2;
    if ((puVar2 = (u32 *)FUN_00000bcc(0xd0)) != 0) {
        FUN_001017dc(puVar2);
        FUN_00056cac(puVar2 + 0xc);
        *puVar2 = (unsigned int)&DAT_003b0a68;
        puVar2[0x1c] = 0;
        puVar2[0x1d] = 0xffffffff;
        puVar2[0x1e] = 0x3f800000;
        puVar2[0x1f] = 0x3f800000;
        FUN_00056cac(puVar2 + 0x20);
        puVar2[0x30] = param_2;
        FUN_00101748(puVar2, &DAT_002cc260);
        FUN_001016c0(puVar2 + 0x20, &DAT_002cc260);
    }
    return puVar2;
}
