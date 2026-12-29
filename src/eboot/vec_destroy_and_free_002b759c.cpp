/* HSTMATCH module=EBOOT.BIN start=0x002b759c end=0x002b764c symbol=FUN_002b759c lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the block is allocated through the member allocate(n, Tag), an empty tag instead of a flag set in both branches; exact match verified; names and types await human review. */
/* Vector of 8-byte polymorphic elements: destroy every element backwards through its virtual destructor, free the block,
   then allocate room for n elements again (FUN_002b764c: length check, operator new(n * 8), out-of-memory abort). The
   second parameter is unused. Names provisional. */
struct Alloc {};   /* the allocator, an empty class */
struct Tag {};     /* chooses the overload, no value */
struct Elem { virtual ~Elem(); int value; };
struct Vec;
extern "C" void FUN_00000a00(void *p);
extern "C" void FUN_002b764c(Vec *self, int n, Tag tag);
struct Vec {
  Elem *data;
  int size;
  unsigned capacity;
  Elem *cut(int n, Alloc) {
    Elem *p = data + size;
    size -= n;
    return p;
  }
  void allocate(int n, Tag tag) { FUN_002b764c(this, n, tag); }
};

extern "C" void FUN_002b759c(Vec *self, int unused, int n)
{
  int count = self->size;
  Elem *p = self->cut(count, Alloc());
  for (; count != 0; --count) {
    --p;
    p->~Elem();
  }
  if (self->data != 0) {
    FUN_00000a00(self->data);
    self->data = 0;
    self->capacity = 0;
  }
  self->allocate(n, Tag());
}
