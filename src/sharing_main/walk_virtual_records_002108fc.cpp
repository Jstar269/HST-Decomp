/* HSTMATCH module=hstp_trans_main.prx start=0x002108fc end=0x00210984 symbol=FUN_002108fc lang=c++ */
/* Clone of src/eboot/walk_virtual_records_0020212c.cpp (hstclone.py tag u5cr3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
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

extern "C" void FUN_002108fc(List *list, Record *value)
{
  if (list->active != 0) {
    for (int i = 0; i < list->count; i++) {
      VC *item = list->items[i];
      if (item != 0)
        item->run(&value[i]);
    }
  }
}
