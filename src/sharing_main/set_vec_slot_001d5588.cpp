/* HSTMATCH module=hstp_trans_main.prx start=0x001d5588 end=0x001d56bc symbol=FUN_001d5588 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Tag {};
struct Alloc {};

struct Vec;
extern "C" {
extern char DAT_00391f58[];
extern char DAT_00392440[];
extern char DAT_00391fac[];
void FUN_001d0468(const char *, const char *, const char *, int);
void FUN_001dce8c(Vec *, unsigned int, char *const *, Tag);
void FUN_000009e4(void *);
int FUN_00014a40(const char *);
char *FUN_00000a90(int);
void FUN_000149a8(char *, const char *);
}

struct Vec {
  char **data;
  unsigned int size;
  unsigned int cap;
  char *&operator[](unsigned int i) { return data[i]; }
  void shrink(unsigned int n, Alloc) { size -= n; }
  void resize(unsigned int sz, char *val) {
    if (sz > size)
      FUN_001dce8c(this, sz - size, &val, Tag());
    else if (sz < size)
      shrink(size - sz, Alloc());
  }
};

struct Obj {
  char pad0[0x50];
  unsigned int limit;
  char pad54[0x10];
  Vec vec;
};

extern "C" void FUN_001d5588(Obj *self, unsigned int idx, const char *s)
{
  if (idx >= self->limit) {
    FUN_001d0468(DAT_00391f58, DAT_00392440, DAT_00391fac, 3626);
    for (;;) {
    }
  }
  if (idx >= self->vec.size)
    self->vec.resize(idx + 1, 0);
  if (self->vec.data[(int)idx] != 0) {
    FUN_000009e4(self->vec.data[(int)idx]);
    self->vec.data[(long)idx] = 0;
  }
  char *&slot = self->vec[idx];
  slot = FUN_00000a90(FUN_00014a40(s) + 1);
  FUN_000149a8(self->vec[idx], s);
}
