/* HSTMATCH module=hstp_trans_main.prx start=0x00288828 end=0x002889e4 symbol=FUN_00288828 lang=c++ */
/* Clone of src/eboot/copy_matrix_call_slot1_00277678.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the object at 0x484 has its matrix as a second base (hst/target_items.h); exact match verified; names and types await human review. */
#include "hst/target_items.h"

struct VC_00288828 {
  virtual void s0();
  virtual void m(int);
  char pad04[0x2c];
};
/* The object at 0x484 has a matrix as its second base, at 0x30. */
struct Placed_00288828 : public VC_00288828, public TargetMatrix {
};
struct Obj_00288828 {
  char pad0[0x474];
  VC_00288828 *f474;
  char pad1[0x484 - 0x478];
  Placed_00288828 *f484;
  char pad2[4];
  VC_00288828 *f48c;
  VC_00288828 *f490;
  VC_00288828 *f494;
  VC_00288828 *f498;
  VC_00288828 *f49c;
  VC_00288828 *f4a0;
  VC_00288828 *f4a4;
  VC_00288828 *f4a8;
  VC_00288828 *f4ac;
  VC_00288828 *f4b0;
  VC_00288828 *f4b4;
  char pad3[0x8e0 - 0x4b8];
  TargetMatrix f8e0;
};

extern "C" void FUN_00108558(VC_00288828 *);

extern "C" void FUN_00288828(Obj_00288828 *o)
{
  o->f484->m(1);
  o->f474->m(0);
  SetMatrix(o->f484, o->f8e0);
  FUN_00108558(o->f484);
  o->f490->m(1);
  o->f494->m(1);
  o->f48c->m(1);
  o->f498->m(1);
  o->f49c->m(1);
  o->f4a0->m(1);
  o->f4a4->m(1);
  o->f4a8->m(1);
  o->f4ac->m(1);
  o->f4b0->m(1);
  o->f4b4->m(1);
}
