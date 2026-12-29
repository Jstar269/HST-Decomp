/* HSTMATCH module=hstp_trans_main.prx start=0x002bc3b4 end=0x002bc4e4 symbol=FUN_002bc3b4 lang=c99 */
/* Clone of src/eboot/allocate_object_002acbf8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: assigned the allocation result in the null-check expression; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/spawn_owner.h"

extern u8 DAT_002cc260;
extern u8 DAT_003b0a68;
extern char DAT_002dc5a0[];
extern char DAT_002dc5a8[];
extern char DAT_002dc5b0[];
extern int FUN_00000bcc();
extern int FUN_00014934();
extern u32 FUN_00056cac();
extern u32 * FUN_001016c0();
extern u32 * FUN_00101748();
extern u32 * FUN_001017dc();

/* Remaining uses of the three named layers. */
typedef struct LayerBudget {
  char pad00[0x54];
  int page01;         /* 0x54 uses left for the layer called "page01" */
  int page02;         /* 0x58 uses left for the layer called "page02" */
  int infobg;         /* 0x5c uses left for the layer called "infobg" */
} LayerBudget;

/* Creates the object for the layer called name. *in_budget is set when the name is one of the three known
   layers and a use was still left; that use is consumed. */
SpawnedObj * FUN_002bc3b4(LayerBudget *budget,int name,u8 *in_budget)
{
  int cmp;
  int left;
  SpawnedObj *obj;
  
  cmp = FUN_00014934(name,DAT_002dc5b0);
  if (cmp == 0) {
    left = budget->page01;
    budget->page01 = left + -1;
    *in_budget = 0 < left;
  }
  else {
    cmp = FUN_00014934(name,DAT_002dc5a8);
    if (cmp == 0) {
      left = budget->page02;
      budget->page02 = left + -1;
      *in_budget = 0 < left;
    }
    else {
      cmp = FUN_00014934(name,DAT_002dc5a0);
      if (cmp == 0) {
        left = budget->infobg;
        budget->infobg = left + -1;
        *in_budget = 0 < left;
      }
      else {
        *in_budget = 0;
      }
    }
  }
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
    FUN_00101748(obj,&DAT_002cc260);
    FUN_001016c0(obj->matB,&DAT_002cc260);
  }
  return obj;
}
