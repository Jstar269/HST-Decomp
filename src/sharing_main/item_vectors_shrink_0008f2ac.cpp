/* HSTMATCH module=hstp_trans_main.prx start=0x0008f2ac end=0x0008f3b8 symbol=FUN_0008f2ac lang=c++ */
/* Clone of src/eboot/item_vectors_shrink_0008da9c.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ItemPairTag {}; /* the empty tag that the functions of this container pass on */
struct ItemPairVec4 {
  float x, y, z, w;
  ItemPairVec4() {}
} __attribute__((aligned(16)));
struct ItemPairRecord {
  int a;
  unsigned char b;
  int c;
  ItemPairVec4 v;
  ItemPairRecord() {}
  ItemPairRecord(const ItemPairRecord &o) : a(o.a), b(o.b), c(o.c), v(o.v) {}
} __attribute__((aligned(16)));
struct ItemPairVector;
extern "C" void FUN_00092d18(ItemPairVector *, unsigned, ItemPairTag);
extern "C" void FUN_00092d28(ItemPairVector *, unsigned, const ItemPairRecord *, ItemPairTag);
struct ItemPairVector {
  ItemPairRecord *data;
  unsigned size;
  unsigned cap;
  unsigned count() const { return size; }
  const ItemPairRecord &at_clamped(unsigned index) const {
    if (index >= size)
      index = size - 1;
    return data[index];
  }
  void resize(unsigned n, const ItemPairRecord &value, ItemPairTag) {
    if (size < n)
      FUN_00092d28(this, n - size, &value, ItemPairTag());
    else if (n < size)
      FUN_00092d18(this, size - n, ItemPairTag());
  }
};
struct ItemPairVectors {
  ItemPairVector a;
  ItemPairVector b;
};
extern "C" void FUN_0008f2ac(ItemPairVectors *self, unsigned limit)
{
  self->a.resize(limit, ItemPairRecord(), ItemPairTag());
  int count = (int)self->b.count();
  int index = 0;
  if (count <= 0)
    return;
  do {
    if (self->b.at_clamped(index).a >= (int)limit) {
      self->b.resize(index, ItemPairRecord(), ItemPairTag());
      break;
    }
    ++index;
  } while (index < count);
}
