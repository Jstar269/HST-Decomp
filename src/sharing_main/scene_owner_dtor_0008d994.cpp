/* HSTMATCH module=hstp_trans_main.prx start=0x0008d994 end=0x0008db80 symbol=FUN_0008d994 lang=c++ */
/* Clone of src/eboot/scene_owner_dtor_0008c248.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): the members have destructors, the four classes over the tree at 0x20 and 0x10 of the table give its null tests; exact match verified; names and types await human review. */
#pragma inline_depth(8)
extern "C" {
extern char DAT_003b0388;
extern int DAT_003ba2c4;
extern int DAT_003f3b20;
extern int DAT_003f3b50;
extern void FUN_00000788(...);
extern void FUN_00000a00(...);
extern void FUN_000429c8(...);
extern void FUN_0005c688(...);
extern void FUN_00108310(...);
extern void FUN_001a0920(...);
extern void FUN_001c6940(...);
extern void FUN_0020c8c4(...);
extern void FUN_00291588(...);
extern void FUN_002a32e8(...);
extern void FUN_00057904(...);
}
struct VC_0 { virtual ~VC_0(); };
struct VC_1 { virtual ~VC_1(); };
extern VC_0 *DAT_003e1a00;
extern VC_1 *DAT_003ea914;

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
  ~CsvTable() { vptr = &DAT_003b0388; }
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

extern "C" Obj *FUN_0008d994(Obj *self, short flag)
{
  if (self != 0) {
    if (DAT_003e1a00 != 0) {
      delete DAT_003e1a00;
      DAT_003e1a00 = 0;
    }
    if (DAT_003ea914 != 0) {
      delete DAT_003ea914;
      DAT_003ea914 = 0;
    }
    if (DAT_003f3b20 != 0) {
      FUN_00291588(DAT_003f3b20, 1);
      DAT_003f3b20 = 0;
    }
    FUN_001a0920();
    FUN_00108310(*self->f0->unk04);
    if (self->f0 != 0) {
      delete self->f0;
      self->f0 = 0;
    }
    if (self->f9cc != 0) {
      FUN_001c6940(self->f9cc, 1);
      self->f9cc = 0;
    }
    FUN_0020c8c4(0);
    FUN_000429c8(DAT_003ba2c4);
    if (DAT_003f3b50 != 0) {
      FUN_002a32e8(DAT_003f3b50);
    }
    self->table.~CsvTable();
    FUN_0005c688(self->unk6d0, -1);
    FUN_00000788(self->actors, FUN_00057904, 0x1b0, 4);
    if (flag > 0) FUN_00000a00(self);
  }
  return self;
}
