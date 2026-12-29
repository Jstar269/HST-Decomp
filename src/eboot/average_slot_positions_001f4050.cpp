/* HSTMATCH module=EBOOT.BIN start=0x001f4050 end=0x001f41e8 symbol=FUN_001f4050 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared group types, whole vectors copied; exact match verified; names and types await human review. */
#include "hst/slot_group.h"

extern const SlotVector DAT_002bc430;
extern char DAT_002ee8d0[];
extern "C" void FUN_0005548c(SlotMatrix *out, SlotNode *node, const char *name);
extern "C" void FUN_001ed4a8(void *a, SlotVector *avg, SlotVector *pos, unsigned char flag);
extern "C" void FUN_001f37e4(SlotGroup *o, GroupSlot *slot, int id, int idx, int a, int b);

/* Average the slots' pelvis translations and report the average and the first slot's node position to the target. */
extern "C" void FUN_001f4050(SlotGroup *group)
{
  float sumx;
  float sumy;
  float sumz;
  SlotVector avg;
  SlotVector pos;
  SlotMatrix pelvis_mat;
  int count;
  int i;

  sumx = 0.0f;
  sumy = 0.0f;
  sumz = 0.0f;
  avg.x = 0.0f;
  avg.y = 0.0f;
  avg.z = 0.0f;
  avg.w = 0.0f;
  pos = DAT_002bc430;
  count = 0;
  for (i = 0; i < SLOT_GROUP_COUNT; i++) {
    GroupSlot *slot = group->slot[i];
    SlotNode *node = slot ? slot->attached : 0;
    if (node != 0) {
      if (group->flag != 0) {
        FUN_001f37e4(group, slot, group->param[i], i, 6, 0);
      }
      FUN_0005548c(&pelvis_mat, node, DAT_002ee8d0);
      SlotVector t = pelvis_mat.r3;
      if (count == 0) {
        pos = node->pos;
      }
      sumx = sumx + t.x;
      count = count + 1;
      sumy = sumy + t.y;
      sumz = sumz + t.z;
    }
  }
  float count_f = (float)count;
  avg.w = 1.0f;
  avg.x = sumx / count_f;
  avg.y = sumy / count_f;
  avg.z = sumz / count_f;
  FUN_001ed4a8(group->child, &avg, &pos, group->flag ? 0 : 1);
}
