/* HSTMATCH module=EBOOT.BIN start=0x00091cbc end=0x00091d90 symbol=FUN_00091cbc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s256b) corrected by an AI agent: the 7-float table as a float array, the three float arguments of FUN_0006e094 (EABI float regs), the >= 0 test, and the entries read as a typed array; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the entries have the type of model_set.h, the table address and the mode are two variables; exact match verified; names and types await human review. */
#include "hst/model_set.h"

#define ARRAY_HEADER_SIZE 16 /* room that the array constructor keeps in front of the elements */

extern float DAT_002d28b8[]; /* float scale table */
extern void *FUN_000008d8(void *block,void *ctor,void *dtor,int elemSize,int count);
extern void *FUN_00000a90(unsigned int size);
extern void FUN_0006e094(BlobShadow *entry,int mode,float width,float depth,float alpha);
extern BlobShadow *FUN_0006dfe4(BlobShadow *entry);
extern BlobShadow *FUN_0006e024(BlobShadow *entry,short flag);

/* Build the entry table on first use, then (re)initialise every entry from the float table. */
void FUN_00091cbc(ModelSet *self)
{
  int mode;
  u32 index;
  float alpha;
  float size;

  if (self->entries == 0) {
    void *block = FUN_00000a90(MSET_ENTRY_COUNT * sizeof(BlobShadow) + ARRAY_HEADER_SIZE);
    self->entries = FUN_000008d8(block,FUN_0006dfe4,FUN_0006e024,sizeof(BlobShadow),MSET_ENTRY_COUNT);
  }
  if (self->level >= 0) {
    for (index = 0; index < MSET_ENTRY_COUNT; index++) {
      size = DAT_002d28b8[index];
      if (self->level == 0) {
        mode = 2;
        alpha = 0.5f;
      }
      else {
        mode = 1;
        alpha = 1.0f;
      }
      FUN_0006e094(&self->entries[index],mode,size,size,alpha);
    }
  }
}
