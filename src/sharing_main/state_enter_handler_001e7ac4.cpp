/* HSTMATCH module=hstp_trans_main.prx start=0x001e7ac4 end=0x001e7c50 symbol=FUN_001e7ac4 lang=c++ */
/* Clone of src/eboot/state_enter_handler_001d9a0c.cpp (hstclone.py tag c21sn4s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the hidden flag as one condition, passed as bool; exact match verified; names and types await human review. */
#include "hst/handler_obj.h"

/* Virtual interface of the object returned by FUN_0008f170. */
struct SubC {
  virtual void m0();
  virtual void m1();
  virtual void m2();
  virtual void m3();
};
/* Pair of words: a target and a pending value. */
struct Holder {
  int target;
  int pending;
};

extern "C" {
extern int DAT_003f4668;
extern int DAT_003f3b48;
extern Holder *DAT_003f398c;
extern int DAT_003e1a08;
int FUN_002ad26c(int);
int FUN_002a28c8(int);
void FUN_00241490(Holder *);
void FUN_0027dbec(void *);
void FUN_00105470(int, bool);
void FUN_00108aec(HandlerObj *);
void FUN_00108cec(HandlerObj *, float, int);
void FUN_00108da0(HandlerObj *);
void FUN_002b3aec(void *);
SubC *FUN_0008f170(int);
}

static inline bool IsHidden(HandlerObj *self)
{
  return DAT_003f398c->pending != 1 || self->state == 1 || self->state == 2;
}

/* Returns early when the checks on the two globals (FUN_002ad26c, FUN_002a28c8) report nonzero; otherwise refreshes the widgets and calls the helper objects in order. */
extern "C" void FUN_001e7ac4(HandlerObj *self)
{
  if (DAT_003f4668 != 0 && FUN_002ad26c(DAT_003f4668) != 0)
    return;
  if (DAT_003f3b48 != 0 && FUN_002a28c8(DAT_003f3b48) != 0) {
    if (self->state == 3)
      FUN_00241490(DAT_003f398c);
    return;
  }
  FUN_0027dbec(self->unk530);
  self->unk1110.m3();
  if (self->state == 3)
    FUN_00241490(DAT_003f398c);
  FUN_00105470(self->unk514, IsHidden(self));
  self->unk119c->m2(1);
  FUN_00108aec(self);
  self->unk119c->m2(0);
  FUN_00108cec(self, 1002.0f, 1);
  self->unk119c->m12(1);
  FUN_00108da0(self);
  FUN_002b3aec(self->unk290);
  FUN_0008f170(DAT_003e1a08)->m3();
}
