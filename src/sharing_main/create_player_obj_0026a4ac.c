/* HSTMATCH module=hstp_trans_main.prx start=0x0026a4ac end=0x0026a598 symbol=FUN_0026a4ac lang=c99 */
/* Clone of src/eboot/create_player_obj_00259ffc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent: reconstructed player string branch, decrement condition, and if ((puVar2 = alloc())) pattern; readability pass; exact match verified; names and types await human review. */

#include "hst/types.h"
#include "hst/spawn_owner.h"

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

/* Creates the player object for name. *in_budget is set when the name matches this owner's string
   (s_player or d_player, by mode flag) and a use was still left; that use is consumed. */
SpawnedObj *FUN_0026a4ac(SpawnOwner *owner, int name, char *in_budget)
{
    const char *owner_str;
    if (owner->altNames != '\0') {
        owner_str = DAT_002dada0;
    } else {
        owner_str = DAT_002dad94;
    }

    if (FUN_00014934(name, owner_str) == 0) {
        int val = owner->remaining;
        owner->remaining = val - 1;
        *in_budget = 0 < val;
    } else {
        *in_budget = 0;
    }

    SpawnedObj *obj;
    if ((obj = (SpawnedObj *)FUN_00000bcc(SPAWNED_OBJ_SIZE)) != 0) {
        FUN_001017dc(obj);
        FUN_00056cac(obj->matA);
        obj->vtable = &DAT_003b0a68;
        obj->unk70 = 0;
        obj->link = SPAWNED_NO_LINK;
        obj->unk78 = 1.0f;
        obj->unk7c = 1.0f;
        FUN_00056cac(obj->matB);
        obj->name = name;
        FUN_00101748(obj, &DAT_002cc260);
        FUN_001016c0(obj->matB, &DAT_002cc260);
    }
    return obj;
}
