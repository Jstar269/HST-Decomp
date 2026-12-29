/* HSTMATCH module=hstp_trans_main.prx start=0x000579bc end=0x00057aac symbol=FUN_000579bc lang=c++ */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): initialize the two motion tracks and controller fields, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loop over the two tracks; the callee takes an empty type tag as last argument; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

/* Type tag without members, as the template library passes one to choose an overload. */
struct TypeTag {};

extern "C" void * FUN_000114c0(void *,int,u32);
extern "C" void FUN_0005a2dc(void *,int);
extern "C" void FUN_0005a59c(void *,u32,TypeTag);

extern "C" void FUN_000579bc(TrackController *self)
{
  self->unkec = 1;
  for (u32 i = 0; i < 2; i++) {
    FUN_000114c0(&self->tracks[i], 0, sizeof(MotionTrack));
    self->tracks[i].motion = -1;
    self->tracks[i].unk10 = 0x3f800000;
    self->tracks[i].unk20 = 0xffffffff;
  }
  self->lo = 0;
  self->hi = 0;
  self->unk160 = 0;
  self->unk164 = 0;
  self->unk168 = 0;
  self->unk16c = 0;
  self->unk170 = 1;
  self->unk171 = 0;
  FUN_0005a59c(&self->unk174,self->unk178,TypeTag());
  self->unk180 = 0;
  self->unk184 = 0x3f800000;
  self->unk190 = 0;
  self->unk194 = 0;
  self->unk198 = 0;
  self->unk1a0 = 0;
  self->unk1a4 = 0;
  self->unk1a8 = 1;
  if (self->unke8 < 4) {
    FUN_0005a2dc(&self->unke0,4);
  }
}
