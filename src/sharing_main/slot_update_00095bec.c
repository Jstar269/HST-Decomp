/* HSTMATCH module=hstp_trans_main.prx start=0x00095bec end=0x00095cc8 symbol=FUN_00095bec lang=c99 */
/* Clone of src/eboot/slot_update_00093cc8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: local declaration order changed (uVar3, iVar2, piVar1) to fix the saved-register assignment; readability pass; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern int DAT_002ceaac; /* slot indices in update order, MODEL_SLOT_COUNT entries */
extern void FUN_00055b64();
extern void FUN_00059e58();
extern void FUN_0005fec8();
extern void FUN_00096924();

/* Per-frame update of every model slot in table order. */
void FUN_00095bec(ModelSet *self)
{
  u32 i;
  ModelObj *model;
  int *slot_index;

  i = 0;
  slot_index = &DAT_002ceaac;
  do {
    model = self->model[*slot_index];
    if (model != 0) {
      if (((model->unk1b0 == 5) && (model->unk180 == 0)) &&
         (self->model[MODEL_SLOT_MAIN] != 0)) {
        FUN_00055b64(model,self->model[MODEL_SLOT_MAIN]->unk30);
      }
      FUN_00059e58(model);
      FUN_0005fec8(model);
      if (model->unk1b0 == 2) {
        FUN_00096924(self->unk80,self->model[MODEL_SLOT_MAIN]);
        FUN_00096924(self->unkb0,self->model[MODEL_SLOT_MAIN]);
      }
    }
    i = i + 1;
    slot_index = slot_index + 1;
  } while (i < MODEL_SLOT_COUNT);
}
