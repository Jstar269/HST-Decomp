/* HSTMATCH module=hstp_trans_main.prx start=0x001d4dd0 end=0x001d4e98 symbol=FUN_001d4dd0 lang=c++ data=0x003923d8 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): push_back hands on to append with the tag of the element kind; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x003923d8-0x003923fe) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Registers a gimmick under the index pair (x, y): FUN_001d4be0 adds it to the vector at +0x40 when not yet present,
   FUN_001d5398 reports an existing gimmick with the same index (logged through the empty variadic stub FUN_001d0468
   with "warning! same gimmick index (%d, %d)\n"), the pair is stored in the gimmick and the gimmick appended to the
   vector at +0x70 (FUN_001dcc30 grows it). Names provisional. */
struct Alloc {};
struct PointerTag {};
struct Gimmick {
  char pad[0x30];
  int x;
  int y;
};
struct GVec;
extern "C" void FUN_001dcc30(GVec *v, Gimmick *const *x, Alloc a);
struct GVec {
  Gimmick **data;
  unsigned size;
  unsigned capacity;
  Gimmick *&at(unsigned i) { return data[i]; }
  Gimmick *&back() { return at(size - 1); }
  /* Pointers are appended by assignment. */
  void append(Gimmick *const &x, PointerTag)
  {
    if (size < capacity) {
      ++size;
      back() = x;
    } else {
      FUN_001dcc30(this, &x, Alloc());
    }
  }
  void push_back(Gimmick *const &x) { append(x, PointerTag()); }
};
struct Mgr {
  char pad[0x70];
  GVec gimmicks;
};
extern "C" {
void FUN_001d4be0(Mgr *self, Gimmick *g);
int FUN_001d5398(Mgr *self, int x, int y);
void FUN_001d0468(...);
}

extern "C" void FUN_001d4dd0(Mgr *self, int x, int y, Gimmick *g)
{
  FUN_001d4be0(self, g);
  if (FUN_001d5398(self, x, y))
    FUN_001d0468("warning! same gimmick index (%d, %d)\n", x, y);
  g->x = x;
  g->y = y;
  self->gimmicks.push_back(g);
}
