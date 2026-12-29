/* HSTMATCH module=hstp_trans_main.prx start=0x002a4d70 end=0x002a4dc0 symbol=FUN_002a4d70 lang=c99 */
/* Clone of src/eboot/set_target_00293764.c (hstclone.py tag u5fr3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the target lookup result; exact match verified; names and types await human review. */
#include "hst/komono_obj.h"

extern void FUN_00058b84(ModelHolder *, int);
typedef struct TargetInfo {
  char pad00[0x58];
  int unk58;
} TargetInfo;

extern TargetInfo *FUN_0029a220(int);

/* Stores the target and forwards its +0x58 value (0 when cleared) to the sub-object. */
void FUN_002a4d70(KomonoObj *obj, int target)
{
  obj->target = target;
  if (target != 0) {
    TargetInfo *info = FUN_0029a220(target);
    FUN_00058b84(obj->sub, info->unk58);
  }
  else {
    FUN_00058b84(obj->sub, 0);
  }
}
