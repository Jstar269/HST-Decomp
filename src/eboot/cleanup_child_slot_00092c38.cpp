/* HSTMATCH module=EBOOT.BIN start=0x00092c38 end=0x00092d10 symbol=FUN_00092c38 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the delete with its null test is an inline helper, and the index words are written as the array of the shared type; loop unrolling is off, as in other objects; exact match verified; names and types await human review. */
#include "hst/char_model.h"

#pragma opt_unroll_loops off

#define INDEX_COUNT 7

struct DeletableItem {
  virtual ~DeletableItem();
};

extern "C" {
void FUN_0005d818(void *, int);
void FUN_00092258(CharModel *self);
}

static inline void DeleteItem(ModelItem *&item)
{
  if (item) {
    delete (DeletableItem *)item;
    item = 0;
  }
}

/* Deletes the model item in the given slot, clears the extra state tied to slots 0, 2 and 5,
   then refreshes the flags. Does nothing if the slot is empty. */
extern "C" void FUN_00092c38(CharModel *self, int slot)
{
  if (self->item[slot]) {
    DeleteItem(self->item[slot]);
    if (slot == 0 && self->unk70 != 0) {
      FUN_0005d818(self->unk70, 1);
      self->unk70 = 0;
    }
    if (slot == 2) {
      for (unsigned int i = 0; i < INDEX_COUNT; i++) {
        self->index[i] = CHAR_INDEX_NONE;
      }
    }
    if (slot == 5) {
      self->unk20 = CHAR_INDEX_NONE;
    }
    FUN_00092258(self);
  }
}
