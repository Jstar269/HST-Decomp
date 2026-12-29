/* HSTMATCH module=hstp_trans_main.prx start=0x00132a58 end=0x00132ae0 symbol=FUN_00132a58 lang=c99 */
/* Clone of src/eboot/FUN_001277e8.c (hstclone.py tag x23) corrected by an AI agent (Claude Code, claude-opus-5-6): indexed MotionEntry records, handed on by an inline function that takes a missing motion too; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null test of a table entry's address, which can't fail, inside the inline function; the source is exact with the test in the loop too, and not without it. */
#include "hst/motion_obj.h"

extern MotionEntry *DAT_003e47e8;  /* the motion table, MOTION_TABLE_COUNT entries */
extern void FUN_00058090(MotionItem *, int, MotionEntry *, int);
extern void FUN_00094eb8(MotionObj *);
/* Gives the item one motion of the table, if there is one. */
static inline void SetMotion(MotionItem *item, int index, MotionEntry *entry)
{
  if (entry != 0 && entry->unk00 != 0)
    FUN_00058090(item, index, entry, 0);
}
/* Gives the item of the object all motions of the table. */
void FUN_00132a58(MotionObj *self)
{
  FUN_00094eb8(self);
  MotionItem *item = self->item;
  if (item != 0) {
    for (int i = 0; i < MOTION_TABLE_COUNT; i++)
      SetMotion(item, i, &DAT_003e47e8[i]);
  }
}
