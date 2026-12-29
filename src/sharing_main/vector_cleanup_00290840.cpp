/* HSTMATCH module=hstp_trans_main.prx start=0x00290840 end=0x002908f4 symbol=FUN_00290840 lang=c++ */
/* Clone of src/eboot/vector_cleanup_0027f3cc.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the deleting virtual call and modeled count clearing through an allocator-tagged shrink; readability pass; exact match verified; names and types await human review. */

extern "C" void FUN_00000a00(void *);

struct Item {
  virtual void destroy(int);
  char pad04[0x28 - 4];
};
struct AllocatorTag {};
struct ItemVector {
  Item *data;
  int size;
  void shrink(int n,AllocatorTag tag) { size -= n; }
};

/* Deleting destructor of an item vector: destroys the items from the back, frees the data block and
   frees the object when delete_flag > 0. */
extern "C" ItemVector * FUN_00290840(ItemVector *self,short delete_flag)
{
  int remaining;
  Item *item;
  
  if (self != 0) {
    remaining = self->size;
    item = self->data + remaining;
    self->shrink(remaining,AllocatorTag());
    for (; remaining != 0; remaining = remaining + -1) {
      item = item - 1;
      item->destroy(-1);
    }
    if (self->data != 0) {
      FUN_00000a00(self->data);
    }
    if (0 < delete_flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
