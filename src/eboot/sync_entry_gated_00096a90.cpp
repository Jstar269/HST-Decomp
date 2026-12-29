/* HSTMATCH module=EBOOT.BIN start=0x00096a90 end=0x00096c2c symbol=FUN_00096a90 lang=c++ helpers=FUN_00096994@0x00096994-0x000969c0 data=0x002d438c */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): the tests and the two directions are inline functions (the debug text names ReceivePoint); the empty debug print is defined in front of the function and placed with helpers=, so its result no longer needs a use; data: its string literal is defined in place and placed with data=; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad0[0x148];
  int idx;
  char pad1[0x68];
  u8 flag;
  char pad2[0x143];
  u8 b2f8;
  char b2f9;
  int w2fc;
} Obj;

typedef struct {
  char pad[0x780];
  int w780;
} Mgr;

typedef struct {
  char pad0[0x5c];
  u8 b5c;
  char pad1[0x3f];
  int w9c;
} Sys;

typedef struct {
  u8 b0;
  char pad[0x137];
  u8 b138;
  char b139;
  int w13c;
} Entry;

extern u8 DAT_003386b8;
extern Mgr *DAT_00338af0;
extern Sys *DAT_00338b44;
extern "C" {
static void FUN_00096994(...)
{
}

Entry *FUN_000c4ba0(Mgr *manager, int index);
}

static inline bool IsActive() { return DAT_003386b8 != 0; }
static inline bool IsSender(const Obj *o) { return IsActive() && !o->flag; }
static inline bool IsReceiver(const Obj *o) { return IsActive() && o->flag; }

/* Writes the two values into the entry of this object, with the manager's count. */
static inline void SendPoint(Obj *o, u8 b138, char b139)
{
  if (IsSender(o) && DAT_00338af0 != 0) {
    Entry *e = FUN_000c4ba0(DAT_00338af0, o->idx);
    e->w13c = DAT_00338af0->w780;
    e->b138 = b138;
    e->b139 = b139;
  }
}

/* Takes the two values from the entry when they are new. */
static inline void ReceivePoint(Obj *o)
{
  if (IsReceiver(o) && DAT_00338af0 != 0) {
    Entry *e = FUN_000c4ba0(DAT_00338af0, o->idx);
    if (e->b0 != 0 && o->w2fc != e->w13c) {
      FUN_00096994("ReceivePoint %d %d\n", e->b138, e->b139);
      o->b2f8 = e->b138;
      o->b2f9 = e->b139;
      o->w2fc = e->w13c;
    }
  }
}

/* The sender writes its values into its entry when they have changed; a receiver takes them from there. */
extern "C" void FUN_00096a90(Obj *o)
{
  if (IsActive() && DAT_00338af0 != 0) {
    if (IsSender(o)) {
      u8 mode = DAT_00338b44->b5c;
      int ch = DAT_00338b44->w9c;
      Entry *e = FUN_000c4ba0(DAT_00338af0, o->idx);
      if (e->b138 != mode || e->b139 != ch)
        SendPoint(o, mode, ch);
    }
    if (IsReceiver(o))
      ReceivePoint(o);
  }
}
