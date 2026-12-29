/* HSTMATCH module=hstp_trans_main.prx start=0x0012dc54 end=0x0012dd1c symbol=FUN_0012dc54 lang=c++ */
/* Clone of src/eboot/dtor_delete_members_00122a80.cpp (hstclone.py tag c45): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed members of actor_state.h, and a plain loop over the children; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: loop index declared before the member pointer (s-register order); exact match verified; names and types await human review. */
#include "hst/actor_state.h"

/* Object behind a slot word; its class is known only by the virtual destructor. */
struct Child { virtual ~Child(); };

extern "C" {
extern const char DAT_003b12f4[];                 /* class table */
void FUN_00000a00(void *p);                       /* operator delete */
void FUN_0001ed28(ActorState *self, int flag);    /* base destructor */
void FUN_002251c8(int helper, int flag);          /* its deleting destructor */
}

/* Destructor: deletes the three child objects and the helper object, runs the base destructor, frees when flag > 0. */
extern "C" ActorState *FUN_0012dc54(ActorState *self, short flag)
{
  int i;

  if (self != 0) {
    self->vtable = DAT_003b12f4;
    for (i = 0; i < ACTOR_CHILD_COUNT; i++) {
      if (self->children[i] != 0) {
        delete (Child *)self->children[i];
        self->children[i] = 0;
      }
    }
    if (self->unk54 != 0) {
      FUN_002251c8(self->unk54, 1);
      self->unk54 = 0;
    }
    FUN_0001ed28(self, 0);
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
