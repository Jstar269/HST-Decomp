/* HSTMATCH module=EBOOT.BIN start=0x001e7af4 end=0x001e7b08 symbol=FUN_001e7af4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma exceptions off
struct Target { virtual void v0(); virtual void v1(); };
struct Obj { char pad[0x2460]; Target *target; };
extern "C" void FUN_001e7af4(Obj *self) { self->target->v1(); }
