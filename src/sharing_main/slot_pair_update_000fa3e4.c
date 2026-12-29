/* HSTMATCH module=hstp_trans_main.prx start=0x000fa3e4 end=0x000fa5a4 symbol=FUN_000fa3e4 lang=c99 */
/* Reconstruction by an AI agent (port of src/eboot/slot_pair_update_000f4cf0.c, its twin: addresses substituted by try/twins-20261026/port.py; no other change); corrected by an AI agent (Codex, gpt-6.3-astra): walk the paired items and table rows and use the winning team field; corrected by an AI agent (Claude Code, claude-opus-5-6): index the items, the table and the ids in one loop; exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/types.h"
#include "hst/inp_panes.h"

extern PaneItemDef DAT_0037eacc[];
extern RuleObj *DAT_003e1e84;
extern unsigned char DAT_003eabd3;
extern unsigned char DAT_003eacf3;
extern void FUN_000e22ec();


void FUN_000fa3e4(PairPane *self)
{
  int i;
  PaneItem *target;
  int sum;
  int value;
  int base;
  unsigned char found;
  u32 ids[2];
  int mode;

  FUN_000e22ec(DAT_003e1e84,ids,&found,&mode);
  self->unk210 = 0;
  self->mode = mode;
  self->unk218 = 1;
  for (i = 0; i < 2; i++) {
    base = DAT_0037eacc[64 + i].value;
    if (found != 0) {
      target = self->items[i];
      target->unk24 = base + 4;
      target->unk28 = base + 4;
    }
    else if (mode == -1) {
      sum = base + ids[i];
      target = self->items[i];
      target->unk24 = sum;
      target->unk28 = sum;
    }
    else if (mode == 0) {
      target = self->items[0];
      target->unk24 = base + 5;
      target->unk28 = base + 5;
      target = self->items[1];
      target->unk24 = base + 3;
      target->unk28 = base + 3;
    }
    else if (mode == 1) {
      target = self->items[0];
      target->unk24 = base + 3;
      target->unk28 = base + 3;
      target = self->items[1];
      target->unk24 = base + 5;
      target->unk28 = base + 5;
    }
    value = self->items[i]->unk24;
    target = self->items[i + 2];
    target->unk24 = value;
    target->unk28 = value;
    if (found != 0) {
      self->selected[i] = 0;
      self->unk210 = 1;
    }
    if ((ids[0] == DAT_003eabd3) && (ids[1] == DAT_003eacf3)) {
      self->selected[i] = 0;
      self->unk210 = 1;
      self->unk218 = 0;
    }
    else if (ids[0] == ids[1]) {
      self->selected[i] = DAT_003e1e84->unk9c == i;
      self->unk210 = 1;
    }
    else {
      self->selected[i] = DAT_003e1e84->unk9c == i;
    }
  }
  self->unk1f8 = 0;
}
