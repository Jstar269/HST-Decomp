/* HSTMATCH module=EBOOT.BIN start=0x0008c248 end=0x0008c434 symbol=FUN_0008c248 lang=c++ */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): the members have destructors, the four classes over the tree at 0x20 and 0x10 of the table give its null tests; exact match verified; names and types await human review. */
#pragma inline_depth(8)
extern "C" {
extern char DAT_003070bc;
extern int DAT_00310fc4;
extern int DAT_0034a7f0;
extern int DAT_0034a820;
extern void FUN_00000788(...);
extern void FUN_00000a00(...);
extern void FUN_000429a0(...);
extern void FUN_0005ba00(...);
extern void FUN_00102958(...);
extern void FUN_00194110(...);
extern void FUN_001b8c54(...);
extern void FUN_001fe0f4(...);
extern void FUN_00280114(...);
extern void FUN_00291cdc(...);
extern void FUN_00056cb0(...);
}
struct VC_0 { virtual ~VC_0(); };
struct VC_1 { virtual ~VC_1(); };
extern VC_0 *DAT_003386c0;
extern VC_1 *DAT_003415d4;

/* The tree at 0x66338; the classes over it have no destructor of their own. */
struct NameTree {
  int unk00[4];
  ~NameTree();
};
struct TreeLayer4 : NameTree {};
struct TreeLayer3 : TreeLayer4 {};
struct TreeLayer2 : TreeLayer3 {};
struct TreeLayer1 : TreeLayer2 {};

struct CsvBase {
  void *vptr;
  int unk04[3];
  ~CsvBase();
};
struct CsvTable : CsvBase {
  TreeLayer1 columns;               /* 0x10 */
  TreeLayer1 rows;                  /* 0x20 */
  ~CsvTable() { vptr = &DAT_003070bc; }
};

struct Resource {
  virtual ~Resource();
  int **unk04;
};
struct Actor { char unk000[0x1b0]; };

struct Obj {
  Resource *f0;
  char pad04[0xc];
  Actor actors[4];                  /* 0x010 */
  char unk6d0[0x990 - 0x6d0];
  CsvTable table;                   /* 0x990 */
  char pad9c0[0x9cc - 0x9c0];
  int *f9cc;
};

extern "C" Obj *FUN_0008c248(Obj *self, short flag)
{
  if (self != 0) {
    if (DAT_003386c0 != 0) {
      delete DAT_003386c0;
      DAT_003386c0 = 0;
    }
    if (DAT_003415d4 != 0) {
      delete DAT_003415d4;
      DAT_003415d4 = 0;
    }
    if (DAT_0034a7f0 != 0) {
      FUN_00280114(DAT_0034a7f0, 1);
      DAT_0034a7f0 = 0;
    }
    FUN_00194110();
    FUN_00102958(*self->f0->unk04);
    if (self->f0 != 0) {
      delete self->f0;
      self->f0 = 0;
    }
    if (self->f9cc != 0) {
      FUN_001b8c54(self->f9cc, 1);
      self->f9cc = 0;
    }
    FUN_001fe0f4(0);
    FUN_000429a0(DAT_00310fc4);
    if (DAT_0034a820 != 0) {
      FUN_00291cdc(DAT_0034a820);
    }
    self->table.~CsvTable();
    FUN_0005ba00(self->unk6d0, -1);
    FUN_00000788(self->actors, FUN_00056cb0, 0x1b0, 4);
    if (flag > 0) FUN_00000a00(self);
  }
  return self;
}
