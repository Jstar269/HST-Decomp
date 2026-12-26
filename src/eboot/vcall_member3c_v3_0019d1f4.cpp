/* HSTMATCH module=EBOOT.BIN start=0x0019d1f4 end=0x0019d208 symbol=FUN_0019d1f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma exceptions off
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct Obj { char pad[0x3c]; Target *target; };
extern "C" void FUN_0019d1f4(Obj *self) { self->target->v3(); }
