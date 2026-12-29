/* HSTMATCH module=hstp_trans_main.prx start=0x0018a1ac end=0x0018a244 symbol=FUN_0018a1ac lang=c99 */
/* Clone of src/eboot/FUN_0017dab8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a, variant v0) corrected by an AI agent: if/else order inverted and the float product regrouped to the retail evaluation order; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_mgr.h"

extern int FUN_00177ea4();
extern int FUN_00212c68();

/* Value of slot `slot` scaled by the settings, and by a per-id factor when the slot's model id is in range. */
float FUN_0018a1ac(SlotMgr *self,int slot)
{
  SlotObj *obj;
  float *id_scale;
  float *settings;
  int id;
  float result;
  
  obj = self->entries[slot]->obj;
  id = 0;
  if (obj != 0) {
    id = obj->id;
  }
  if ((id >= 0) && (id <= 0xe)) {
    id_scale = (float *)FUN_00212c68();
    settings = (float *)FUN_00177ea4();
    result = *id_scale * (self->value * *settings);
  }
  else {
    settings = (float *)FUN_00177ea4();
    result = self->value * *settings;
  }
  return result;
}
