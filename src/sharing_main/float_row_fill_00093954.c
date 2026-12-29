/* HSTMATCH module=hstp_trans_main.prx start=0x00093954 end=0x00093a28 symbol=FUN_00093954 lang=c99 */
/* Clone of src/eboot/float_row_fill_00091cbc.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries have the type of model_set.h, the table address and the mode are two variables; exact match verified; names and types await human review. */
#include "hst/model_set.h"

#define ARRAY_HEADER_SIZE 16 /* room that the array constructor keeps in front of the elements */

extern float DAT_00378ad4[]; /* float scale table */
extern void *FUN_000008d8(void *block,void *ctor,void *dtor,int elemSize,int count);
extern void *FUN_00000a90(unsigned int size);
extern void FUN_0006f75c(BlobShadow *entry,int mode,float width,float depth,float alpha);
extern BlobShadow *FUN_0006f680(BlobShadow *entry);
extern BlobShadow *FUN_0006f6ec(BlobShadow *entry,short flag);

/* Build the entry table on first use, then (re)initialise every entry from the float table. */
void FUN_00093954(ModelSet *self)
{
  int mode;
  u32 index;
  float alpha;
  float size;

  if (self->entries == 0) {
    void *block = FUN_00000a90(MSET_ENTRY_COUNT * sizeof(BlobShadow) + ARRAY_HEADER_SIZE);
    self->entries = FUN_000008d8(block,FUN_0006f680,FUN_0006f6ec,sizeof(BlobShadow),MSET_ENTRY_COUNT);
  }
  if (self->level >= 0) {
    for (index = 0; index < MSET_ENTRY_COUNT; index++) {
      size = DAT_00378ad4[index];
      if (self->level == 0) {
        mode = 2;
        alpha = 0.5f;
      }
      else {
        mode = 1;
        alpha = 1.0f;
      }
      FUN_0006f75c(&self->entries[index],mode,size,size,alpha);
    }
  }
}
