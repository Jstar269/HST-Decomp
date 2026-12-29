/* HSTMATCH module=EBOOT.BIN start=0x000f4cf0 end=0x000f4eb0 symbol=FUN_000f4cf0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a3, variant v0c) corrected by an AI agent (Codex, gpt-6.3-astra): walk the paired items and table rows and use the winning team field; corrected by an AI agent (Claude Code, claude-opus-5-6): index the items, the table and the ids in one loop; exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/types.h"
#include "hst/inp_panes.h"

extern PaneItemDef DAT_002d7cf4[];
extern RuleObj *DAT_00338b44;
extern unsigned char DAT_0034189b;
extern unsigned char DAT_003419bb;
extern void FUN_000de100();


void FUN_000f4cf0(PairPane *self)
{
  int i;
  PaneItem *target;
  int sum;
  int value;
  int base;
  unsigned char found;
  u32 ids[2];
  int mode;

  FUN_000de100(DAT_00338b44,ids,&found,&mode);
  self->unk210 = 0;
  self->mode = mode;
  self->unk218 = 1;
  for (i = 0; i < 2; i++) {
    base = DAT_002d7cf4[64 + i].value;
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
    if ((ids[0] == DAT_0034189b) && (ids[1] == DAT_003419bb)) {
      self->selected[i] = 0;
      self->unk210 = 1;
      self->unk218 = 0;
    }
    else if (ids[0] == ids[1]) {
      self->selected[i] = DAT_00338b44->unk9c == i;
      self->unk210 = 1;
    }
    else {
      self->selected[i] = DAT_00338b44->unk9c == i;
    }
  }
  self->unk1f8 = 0;
}
