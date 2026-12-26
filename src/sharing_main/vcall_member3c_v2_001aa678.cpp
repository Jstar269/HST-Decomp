/* HSTMATCH module=hstp_trans_main.prx start=0x001aa678 end=0x001aa68c symbol=FUN_001aa678 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma exceptions off
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct Obj { char pad[0x3c]; Target *target; };
extern "C" void FUN_001aa678(Obj *self) { self->target->v2(); }
