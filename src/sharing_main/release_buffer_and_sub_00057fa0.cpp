/* HSTMATCH module=hstp_trans_main.prx start=0x00057fa0 end=0x00057ff4 symbol=FUN_00057fa0 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the release of the array as delete[] of a class with a constructor, in C++; exact match verified; names and types await human review. */
struct Item { Item(); int x; };
struct Obj {
  char pad[0x168];
  void *sub;    /* 0x168 */
  Item *buf;    /* 0x16c */
};
extern "C" void FUN_00056de8(void *sub, int flag);

/* Frees the item array and the sub-object. */
extern "C" void FUN_00057fa0(Obj *o)
{
  if (o->buf != 0) {
    delete[] o->buf;
    o->buf = 0;
  }
  if (o->sub != 0) {
    FUN_00056de8(o->sub, 1);
    o->sub = 0;
  }
}
