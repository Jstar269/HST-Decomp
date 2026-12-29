/* HSTMATCH module=hstp_trans_main.prx start=0x002b85a0 end=0x002b8778 symbol=FUN_002b85a0 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): items, part lists and int lists are classes with destructors; the arrays are indexed; objects are deleted with the macro that other sources use; exact match verified; names and types await human review. MATCH-PENDING matching idiom: f3124 is tested for null twice, in front of SAFE_DELETE and in it. */
extern "C" {
extern char DAT_003b31e4;
void FUN_00000788(void *, void *, int, int);
void FUN_00000a00(void *);
int FUN_00048e38(int);
void FUN_000b75e8(void *, int);
void FUN_001087a8(void *, int);
void FUN_000540d8();
}
struct VC_0 { virtual ~VC_0(); };
struct Alloc {};
struct Motion { ~Motion(); };   /* the destructor is another function */
struct ScreenPart { ~ScreenPart(); };   /* the destructor is another function */
struct PartVecBase {
  Motion **data;
  unsigned size;
  ~PartVecBase() { FUN_000b75e8(this, 0); }
};
struct PartVec : public PartVecBase {
  void shrink(int n, Alloc) { size -= n; }
  void clear() { shrink(size, Alloc()); }
  ~PartVec() {}
};

/* Deletes an object and forgets it. The last screen part is tested once more before it, as in 0x00057648, 0x00057730 and
   0x000561d4. */
#define SAFE_DELETE(p) \
    if ((p) != 0) {    \
        delete (p);    \
        (p) = 0;       \
    }

struct Item {
  VC_0 *f0;
  PartVec parts;
  ~Item()
  {
    FUN_00048e38(1);
    SAFE_DELETE(f0)
    for (unsigned i = 0; i < parts.size; i++) {
      SAFE_DELETE(parts.data[i])
    }
    parts.clear();
  }
};

struct IntVec {
  int *data;
  unsigned size;
  unsigned cap;
  void shrink(int n, Alloc) { size -= n; }
  void clear() { shrink(size, Alloc()); }
};

struct Obj {
  void *vtbl;
  char pad04[0x30ec - 4];
  IntVec recs[2];
  Item *items[4];
  int pad3114[4];
  ScreenPart *f3124;
  ScreenPart *f3128[4];
};

/* Deleting destructor: deletes the four items and the five screen parts, empties the two lists, then the base. */
extern "C" Obj *FUN_002b85a0(Obj *self, short flag)
{
  if (self != 0) {
    self->vtbl = &DAT_003b31e4;
    for (int i = 0; i < 4; i++) {
      SAFE_DELETE(self->items[i])
      SAFE_DELETE(self->f3128[i])
    }
    if (self->f3124 != 0) {
      SAFE_DELETE(self->f3124)
    }
    for (int j = 0; j < 2; j++)
      self->recs[j].clear();
    FUN_00000788(self->recs, (void *)FUN_000540d8, 12, 2);
    FUN_001087a8(self, 0);
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
