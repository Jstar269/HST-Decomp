/* HSTMATCH module=EBOOT.BIN start=0x0008da9c end=0x0008dba8 symbol=FUN_0008da9c lang=c++ */
/* NEAR MISS: the two stack-frame adjustment words differ. */
struct ItemPairTag {};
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
extern "C" void FUN_00091080(ItemPairVector *, unsigned, ItemPairTag);
extern "C" void FUN_00091090(ItemPairVector *, unsigned, const ItemPairRecord *, ItemPairTag);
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
  void resize(unsigned n, const ItemPairRecord &value) {
    if (size < n)
      FUN_00091090(this, n - size, &value, ItemPairTag());
    else if (n < size)
      FUN_00091080(this, size - n, ItemPairTag());
  }
};
struct ItemPairVectors {
  ItemPairVector a;
  ItemPairVector b;
};
extern "C" void FUN_0008da9c(ItemPairVectors *self, unsigned limit)
{
  self->a.resize(limit, ItemPairRecord());
  int count = (int)self->b.count();
  int index = 0;
  if (count <= 0)
    return;
  do {
    if (self->b.at_clamped(index).a >= (int)limit) {
      self->b.resize(index, ItemPairRecord());
      break;
    }
    ++index;
  } while (index < count);
}
// 67/67 words; only frame adjustment differs (96 vs retail 112 bytes).
// Adding an unused inline resize tag gives byte-exact code but is uncorroborated;
// that version is kept separately as resize_pair_pending_0008da9c.cpp.
// near miss from lane terraflex-20261205 (unreviewed)
