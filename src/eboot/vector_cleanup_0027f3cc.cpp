/* HSTMATCH module=EBOOT.BIN start=0x0027f3cc end=0x0027f480 symbol=FUN_0027f3cc lang=c++ */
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
extern "C" ItemVector * FUN_0027f3cc(ItemVector *self,short delete_flag)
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
