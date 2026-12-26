/* HSTMATCH module=hstp_trans_main.prx start=0x0008f3b8 end=0x0008f568 symbol=FUN_0008f3b8 lang=c++ */
/* Reconstruction by an AI agent: port of push_item_pair_0008dba8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Tag {};
struct Vec4 {
  float x, y, z, w;
  Vec4() {}
} __attribute__((aligned(16)));
struct Item {
  int a;
  unsigned char b;
  int c;
  Vec4 v;
  Item() {}
  Item(const Item &o) : a(o.a), b(o.b), c(o.c), v(o.v) {}
} __attribute__((aligned(16)));
inline void *operator new(unsigned, void *p) { return p; }
struct ItemVec;
extern "C" {
extern const char DAT_00378890[], DAT_003788bc[], DAT_003788e0[];
void FUN_0008f568(const char *, ...);
void FUN_00092cd4(ItemVec *v, const Item *x, Tag t);
}
struct ItemVec {
  Item *data;
  unsigned size;
  unsigned cap;
  void push_back(const Item &x, Tag)
  {
    if (size < cap) {
      Item *p = data + size;
      new (p) Item(x);
      ++size;
    } else {
      FUN_00092cd4(this, &x, Tag());
    }
  }
};
struct Self {
  ItemVec a;
  ItemVec b;
};

extern "C" void FUN_0008f3b8(Self *self, int id, unsigned char flag, int kind, Vec4 v)
{
  Item item;
  item.a = id;
  item.b = flag;
  item.c = kind;
  item.v = v;
  self->a.push_back(item, Tag());
  if (kind == 1)
    self->b.push_back(item, Tag());
  if (!(self->a.size <= 600)) {
    FUN_0008f568(DAT_00378890, DAT_003788bc, DAT_003788e0, 93);
    for (;;) {}
  }
}
