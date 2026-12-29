/* HSTMATCH module=hstp_trans_main.prx start=0x002b4498 end=0x002b44d0 symbol=FUN_002b4498 lang=c++ */
/* Clone of src/eboot/FUN_002a4d08.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the global is a class pointer with its virtual slots, without casts; exact match verified; names and types await human review. */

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

struct Unk_002b4498 {
  char pad000[0x5d0];
  int unk5d0;                 /* 0x5d0 */
};

extern "C" Listener *DAT_003e1a00;

extern "C" void FUN_002b4498(Unk_002b4498 *self)
{
  if (self->unk5d0) {
    DAT_003e1a00->v12(1);
  }
}
