/* HSTMATCH module=hstp_trans_main.prx start=0x00066958 end=0x00066a84 symbol=FUN_00066958 lang=c++ */
/* Reconstruction by an AI agent: port of tree_find_vcall_slot5_0006569c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Obj { virtual void vfn0(); virtual void vfn1(); virtual void vfn2(); virtual int vfn3(); };

struct CsvNode {
  char pad00[0x10];
  int idx; /* 0x10 */
};

struct It { CsvNode *p; void *q; };

struct CsvRow {
  Obj **cols;  /* 0x00 */
  int numCols; /* 0x04 */
  int pad08;   /* 0x08 */
};

static inline Obj **ColAt(CsvRow *row, int i) { return &row->cols[i]; }
struct CsvMap {
  int pad00;
  CsvNode sentinel; /* +0x04 */
};

struct CsvReader {
  void *vtable;     /* 0x00 */
  CsvRow *rows;     /* 0x04 */
  int numRows;      /* 0x08 */
  char pad0c[0x14];
  CsvMap map;       /* 0x20 */
};

extern "C" {
extern const char DAT_002cc4a0[];
extern const char DAT_002cc4b0[];
extern const char DAT_002cc4cc[];
extern const char DAT_00377108[];
extern const char DAT_00377134[];
extern const char DAT_00377148[];
extern const char DAT_00377158[];
int FUN_000670b4(It *it, CsvMap *map, void *arg);
void FUN_0006600c(const char *, ...);
}

extern "C" int FUN_00066958(CsvReader *self, int key, void *arg)
{
  void *pa = arg;
  It it;
  int idx;
  FUN_000670b4(&it, &self->map, &pa);
  if (it.p != &self->map.sentinel) { idx = it.p->idx; } else { idx = -1; }
  if (key >= 0 && idx >= 0) {
    if (!(key < self->numRows)) {
      FUN_0006600c(DAT_00377108, DAT_00377134, DAT_00377148, 204);
      for (;;) {
      }
    }
    CsvRow *row = &self->rows[key];
    if (!(idx < row->numCols)) {
      FUN_0006600c(DAT_002cc4cc, DAT_002cc4b0, DAT_002cc4a0, 210);
      for (;;) {
      }
    }
    return (*ColAt(row, idx))->vfn3();
  }
  FUN_0006600c(DAT_00377108, DAT_00377158, DAT_00377148, 341);
  for (;;) {
  }
}
