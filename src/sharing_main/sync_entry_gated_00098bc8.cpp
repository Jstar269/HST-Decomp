/* HSTMATCH module=hstp_trans_main.prx start=0x00098bc8 end=0x00098d64 symbol=FUN_00098bc8 lang=c++ helpers=FUN_00097e3c@0x00097e3c-0x00097e68 data=0x0037a74c */
/* Clone of src/eboot/sync_entry_gated_00096a90.cpp: addresses substituted; exact match verified; names and types await human review. */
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

extern u8 DAT_003e19f8;
extern Mgr *DAT_003e1e30;
extern Sys *DAT_003e1e84;
extern "C" {
static void FUN_00097e3c(...)
{
}

Entry *FUN_000c8538(Mgr *manager, int index);
}

static inline bool IsActive() { return DAT_003e19f8 != 0; }
static inline bool IsSender(const Obj *o) { return IsActive() && !o->flag; }
static inline bool IsReceiver(const Obj *o) { return IsActive() && o->flag; }

/* Writes the two values into the entry of this object, with the manager's count. */
static inline void SendPoint(Obj *o, u8 b138, char b139)
{
  if (IsSender(o) && DAT_003e1e30 != 0) {
    Entry *e = FUN_000c8538(DAT_003e1e30, o->idx);
    e->w13c = DAT_003e1e30->w780;
    e->b138 = b138;
    e->b139 = b139;
  }
}

/* Takes the two values from the entry when they are new. */
static inline void ReceivePoint(Obj *o)
{
  if (IsReceiver(o) && DAT_003e1e30 != 0) {
    Entry *e = FUN_000c8538(DAT_003e1e30, o->idx);
    if (e->b0 != 0 && o->w2fc != e->w13c) {
      FUN_00097e3c("ReceivePoint %d %d\n", e->b138, e->b139);
      o->b2f8 = e->b138;
      o->b2f9 = e->b139;
      o->w2fc = e->w13c;
    }
  }
}

/* The sender writes its values into its entry when they have changed; a receiver takes them from there. */
extern "C" void FUN_00098bc8(Obj *o)
{
  if (IsActive() && DAT_003e1e30 != 0) {
    if (IsSender(o)) {
      u8 mode = DAT_003e1e84->b5c;
      int ch = DAT_003e1e84->w9c;
      Entry *e = FUN_000c8538(DAT_003e1e30, o->idx);
      if (e->b138 != mode || e->b139 != ch)
        SendPoint(o, mode, ch);
    }
    if (IsReceiver(o))
      ReceivePoint(o);
  }
}
