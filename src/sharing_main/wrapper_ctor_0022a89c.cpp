/* HSTMATCH module=hstp_trans_main.prx start=0x0022a89c end=0x0022a96c symbol=FUN_0022a89c lang=c++ */
/* Clone of src/eboot/wrapper_ctor_0021b328.cpp (hstclone.py tag fm1): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

struct Made;
struct Part;
typedef struct WrapperScreen {
  void *vptr;       /* 0x00 */
  char pad04[0x54]; /* 0x04 */
  Made *layer[1];   /* 0x58 */
  Part *item[1];    /* 0x5c */
} WrapperScreen;

/* Widget created by the base class (only the call used here). */
struct Made {
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6(int mask);
};

struct Part {
  char pad00[0x24];
  int unk24;
};

struct Lookup {
  int pane;
  int id;
  int value;
};

extern int DAT_003b2a90;
extern float DAT_00398354;
extern int DAT_00398418[];
extern Lookup DAT_00398424[];
extern char DAT_00398430;

extern "C" void FUN_0010873c(void *o);
extern "C" void FUN_00109a44(void *o, void *p, int n);
extern "C" void FUN_00108e6c(void *o, float f);
extern "C" void FUN_001090f4(void *o, int m);
extern "C" Made *FUN_00109304(void *o, int a, int b);
extern "C" Part *FUN_00108124(void *a, int b);
extern "C" void FUN_0022a974(void *o);

/* Constructor: builds two child items (one by kind, one by pane index and id) and stores the second item's value in the table. */
extern "C" WrapperScreen *FUN_0022a89c(WrapperScreen *self)
{
  FUN_0010873c(self);
  self->vptr = &DAT_003b2a90;
  FUN_00109a44(self, &DAT_00398430, 1);
  FUN_00108e6c(self, DAT_00398354);
  FUN_001090f4(self, -4097);
  for (int i = 0; i < 1; i++) {
    self->layer[i] = FUN_00109304(self, DAT_00398418[i], 0);
    self->layer[i]->v6(-4097);
  }
  for (int i = 0; i < 1; i++) {
    Lookup *entry = &DAT_00398424[i];
    Part *item = FUN_00108124(self->layer[entry->pane], entry->id);
    self->item[i] = item;
    entry->value = item->unk24;
  }
  FUN_0022a974(self);
  return self;
}
