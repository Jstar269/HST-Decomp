/* HSTMATCH module=EBOOT.BIN start=0x001277e8 end=0x00127870 symbol=FUN_001277e8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent (Claude Code, claude-opus-5-6): indexed MotionEntry records, handed on by an inline function that takes a missing motion too; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null test of a table entry's address, which can't fail, inside the inline function; the source is exact with the test in the loop too, and not without it. */
#include "hst/motion_obj.h"

extern MotionEntry *DAT_0033b4a8;  /* the motion table, MOTION_TABLE_COUNT entries */
extern void FUN_0005743c(MotionItem *, int, MotionEntry *, int);
extern void FUN_00093024(MotionObj *);
/* Gives the item one motion of the table, if there is one. */
static inline void SetMotion(MotionItem *item, int index, MotionEntry *entry)
{
  if (entry != 0 && entry->unk00 != 0)
    FUN_0005743c(item, index, entry, 0);
}
/* Gives the item of the object all motions of the table. */
void FUN_001277e8(MotionObj *self)
{
  FUN_00093024(self);
  MotionItem *item = self->item;
  if (item != 0) {
    for (int i = 0; i < MOTION_TABLE_COUNT; i++)
      SetMotion(item, i, &DAT_0033b4a8[i]);
  }
}
