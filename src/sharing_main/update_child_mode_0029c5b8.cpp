/* HSTMATCH module=hstp_trans_main.prx start=0x0029c5b8 end=0x0029c624 symbol=FUN_0029c5b8 lang=c++ */
/* Clone of src/eboot/update_child_mode_0028adc4.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ModeChild_0029c5b8 {
  virtual void d0();
  virtual void m(int);
  char pad04[0x8c - 4];
  int state;
};
struct ModeOwner_0029c5b8 {
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
  virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
  virtual void m(int, int);
  char pad04[0x70 - 4];
  int state;
  ModeChild_0029c5b8 *child;
  int unk78;
  int unk7c;
};
extern "C" void FUN_00058090(ModeChild_0029c5b8 *, int, int, int);

extern "C" void FUN_0029c5b8(ModeOwner_0029c5b8 *self)
{
  ModeChild_0029c5b8 *child = self->child;
  if (self->state != child->state) {
    child->m(self->state);
  }
  FUN_00058090(self->child, 0, self->unk7c, 0);
  self->m(0, 0);
}
