/* HSTMATCH module=EBOOT.BIN start=0x0021b328 end=0x0021b3f8 symbol=FUN_0021b328 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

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

extern int DAT_003097c4;
extern float DAT_002eff88;
extern int DAT_002f004c[];
extern Lookup DAT_002f0058[];
extern char DAT_002f0064;

extern "C" void FUN_00102e38(void *o);
extern "C" void FUN_00104118(void *o, void *p, int n);
extern "C" void FUN_00103540(void *o, float f);
extern "C" void FUN_001037c8(void *o, int m);
extern "C" Made *FUN_001039d8(void *o, int a, int b);
extern "C" Part *FUN_001026b8(void *a, int b);
extern "C" void FUN_0021b400(void *o);

/* Constructor: builds two child items (one by kind, one by pane index and id) and stores the second item's value in the table. */
extern "C" WrapperScreen *FUN_0021b328(WrapperScreen *self)
{
  FUN_00102e38(self);
  self->vptr = &DAT_003097c4;
  FUN_00104118(self, &DAT_002f0064, 1);
  FUN_00103540(self, DAT_002eff88);
  FUN_001037c8(self, -4097);
  for (int i = 0; i < 1; i++) {
    self->layer[i] = FUN_001039d8(self, DAT_002f004c[i], 0);
    self->layer[i]->v6(-4097);
  }
  for (int i = 0; i < 1; i++) {
    Lookup *entry = &DAT_002f0058[i];
    Part *item = FUN_001026b8(self->layer[entry->pane], entry->id);
    self->item[i] = item;
    entry->value = item->unk24;
  }
  FUN_0021b400(self);
  return self;
}
