/* HSTMATCH module=EBOOT.BIN start=0x0005734c end=0x000573a0 symbol=FUN_0005734c lang=c++ */
/* Clone of src/sharing_main/release_buffer_and_sub_00057fa0.cpp (hstclone.py tag s10170158a3r1e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the release of the array as delete[] of a class with a constructor, in C++; exact match verified; names and types await human review. */
struct Item { Item(); int x; };
struct Obj {
  char pad[0x168];
  void *sub;    /* 0x168 */
  Item *buf;    /* 0x16c */
};
extern "C" void FUN_000561d4(void *sub, int flag);

/* Frees the item array and the sub-object. */
extern "C" void FUN_0005734c(Obj *o)
{
  if (o->buf != 0) {
    delete[] o->buf;
    o->buf = 0;
  }
  if (o->sub != 0) {
    FUN_000561d4(o->sub, 1);
    o->sub = 0;
  }
}
