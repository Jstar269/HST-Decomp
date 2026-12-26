/* HSTMATCH module=hstp_trans_main.prx start=0x0006682c end=0x00066958 symbol=FUN_0006682c lang=c++ */
/* Reconstruction by an AI agent: port of tree_find_vcall_slot4_000655f8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00377108[];
extern const char DAT_00377134[];
extern const char DAT_00377148[];
extern "C" void FUN_0006600c(const char *, ...);
extern const char DAT_002cc4cc[];
extern const char DAT_002cc4b0[];
extern const char DAT_002cc4a0[];
extern const char DAT_00377158[];

struct Node { char pad[16]; int index; };
struct It { Node *p; Node *q; };
struct Obj { virtual void vfn0(); virtual void vfn1(); virtual float vfn2(); };
struct Row { Obj **cells; int count; int capacity; };
struct Reader { void *vptr; Row *rows; int count; char pad[20]; int map; Node end; };
extern "C" int FUN_000670b4(It *, void *, void *);
extern "C" float FUN_0006682c(Reader *self, int key, void *arg)
{
  void *pa = arg;
  It it;
  int idx;
  FUN_000670b4(&it, &self->map, &pa);
  idx = it.p != &self->end ? it.p->index : -1;
  if (key >= 0 && idx >= 0) {
      if (!(key < self->count)) { FUN_0006600c(DAT_00377108, DAT_00377134, DAT_00377148, 204); for (;;) {} }
    Row *row = &self->rows[key];
      if (!(idx < row->count)) { FUN_0006600c(DAT_002cc4cc, DAT_002cc4b0, DAT_002cc4a0, 210); for (;;) {} }
      Obj **cell = &row->cells[idx]; return (*cell)->vfn2();
  }
  if (!(false)) { FUN_0006600c(DAT_00377108, DAT_00377158, DAT_00377148, 331); for (;;) {} }
}
