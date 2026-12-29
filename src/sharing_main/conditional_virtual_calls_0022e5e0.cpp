/* HSTMATCH module=hstp_trans_main.prx start=0x0022e5e0 end=0x0022e66c symbol=FUN_0022e5e0 lang=c++ */
/* Clone of src/eboot/conditional_virtual_calls_0021f06c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Handler { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); };
struct Obj {
    char pad000[0x16c];
    Handler *extra;       /* 0x16c optional second handler */
    char pad170[4];
    Handler sub;          /* 0x174 embedded handler (vtable only) */
    char pad178[0x1d8 - 0x178];
    float unk1d8;         /* 0x1d8 */
    char pad1dc[0x1e4 - 0x1dc];
    unsigned char unk1e4; /* 0x1e4 non-zero: nothing to do */
    char pad1e5[3];
    int unk1e8;           /* 0x1e8 */
    char pad1ec[0x208 - 0x1ec];
    unsigned char unk208; /* 0x208 */
};
extern "C" void FUN_00108aec(Obj *self);
/* Draws the node list unless one of the flags forbids it, then call slot 3 of the embedded handler (when unk1e8 >= 0) and of the extra one. */
extern "C" void FUN_0022e5e0(Obj *self)
{
  if (self->unk1e4 != 0) return;
  if (!(self->unk1d8 > 0.0f)) return;
  if (self->unk208 == 0) return;
  FUN_00108aec(self);
  if (self->unk1e8 >= 0) {
    self->sub.m3();
  }
  Handler *p = self->extra;
  if (p != 0) p->m3();
}
