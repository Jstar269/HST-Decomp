/* HSTMATCH module=EBOOT.BIN start=0x0020212c end=0x002021b4 symbol=FUN_0020212c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): items and records walked by index; exact match verified; names and types await human review. */
struct Record { char data[0x2c0]; };
struct VC { virtual void d0(); virtual void d1(); virtual void run(Record *); };
/* The owner supplies two records between 0xcd0 and the list at 0x1250. */
struct List {
  unsigned char active;
  char padding[3];
  int count;
  VC *items[2];
};

extern "C" void FUN_0020212c(List *list, Record *value)
{
  if (list->active != 0) {
    for (int i = 0; i < list->count; i++) {
      VC *item = list->items[i];
      if (item != 0)
        item->run(&value[i]);
    }
  }
}
