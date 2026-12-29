/* HSTMATCH module=EBOOT.BIN start=0x00122a80 end=0x00122b48 symbol=FUN_00122a80 lang=c++ */
/* Clone of src/sharing_main/dtor_delete_members_0012dc54.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed members of actor_state.h, and a plain loop over the children; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: loop index declared before the member pointer (s-register order); exact match verified; names and types await human review. */
#include "hst/actor_state.h"

/* Object behind a slot word; its class is known only by the virtual destructor. */
struct Child { virtual ~Child(); };

extern "C" {
extern const char DAT_00308028[];                 /* class table */
void FUN_00000a00(void *p);                       /* operator delete */
void FUN_0001f0f0(ActorState *self, int flag);    /* base destructor */
void FUN_002161c4(int helper, int flag);          /* its deleting destructor */
}

/* Destructor: deletes the three child objects and the helper object, runs the base destructor, frees when flag > 0. */
extern "C" ActorState *FUN_00122a80(ActorState *self, short flag)
{
  int i;

  if (self != 0) {
    self->vtable = DAT_00308028;
    for (i = 0; i < ACTOR_CHILD_COUNT; i++) {
      if (self->children[i] != 0) {
        delete (Child *)self->children[i];
        self->children[i] = 0;
      }
    }
    if (self->unk54 != 0) {
      FUN_002161c4(self->unk54, 1);
      self->unk54 = 0;
    }
    FUN_0001f0f0(self, 0);
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
