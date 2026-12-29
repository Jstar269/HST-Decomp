/* HSTMATCH module=hstp_trans_main.prx start=0x000942f4 end=0x000943b8 symbol=FUN_000942f4 lang=c99 */
/* Clone of src/eboot/lookup_and_dispatch_0009265c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v21) corrected by an AI agent: typed the string lookup and dispatch prototypes and used the null-result ternary; readability pass; exact match verified; names and types await human review. */

#include "hst/char_model.h"

extern char DAT_00378b4c[];
extern char DAT_00378b68[];
extern int FUN_0002fea8(struct List *list,char *name);
extern void FUN_00054fb0(ModelCtrl *ctrl,int unk,int bone,int value,int flags);

/* Looks up two named bones on item 5's controller and sends each a value:
   the first the inverse of show, the second show itself. */
void FUN_000942f4(CharModel *self,int show)
{
  ModelCtrl *ctrl;
  struct List *list;
  int bone;
  
  if ((self->item[5] != 0) &&
     (ctrl = self->item[5]->ctrl, ctrl != 0)) {
    list = ctrl->list;
    bone = list != 0 ? FUN_0002fea8(list,DAT_00378b4c) : -1;
    if (bone >= 0) {
      FUN_00054fb0(self->item[5]->ctrl,-1,bone,(show != 0) ^ 1,0);
    }
    list = self->item[5]->ctrl->list;
    bone = list != 0 ? FUN_0002fea8(list,DAT_00378b68) : -1;
    if (bone >= 0) {
      FUN_00054fb0(self->item[5]->ctrl,-1,bone,show,0);
    }
  }
}
