/* HSTMATCH module=EBOOT.BIN start=0x002a4d08 end=0x002a4d40 symbol=FUN_002a4d08 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the global is a class pointer with its virtual slots, without casts; exact match verified; names and types await human review. */

struct Listener {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12(int on);
};

struct Unk_002a4d08 {
  char pad000[0x5d0];
  int unk5d0;                 /* 0x5d0 */
};

extern "C" Listener *DAT_003386c0;

extern "C" void FUN_002a4d08(Unk_002a4d08 *self)
{
  if (self->unk5d0) {
    DAT_003386c0->v12(1);
  }
}
