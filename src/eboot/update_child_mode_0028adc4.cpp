/* HSTMATCH module=EBOOT.BIN start=0x0028adc4 end=0x0028ae30 symbol=FUN_0028adc4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ModeChild_0028adc4 {
  virtual void d0();
  virtual void m(int);
  char pad04[0x8c - 4];
  int state;
};
struct ModeOwner_0028adc4 {
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
  virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
  virtual void m(int, int);
  char pad04[0x70 - 4];
  int state;
  ModeChild_0028adc4 *child;
  int unk78;
  int unk7c;
};
extern "C" void FUN_0005743c(ModeChild_0028adc4 *, int, int, int);

extern "C" void FUN_0028adc4(ModeOwner_0028adc4 *self)
{
  ModeChild_0028adc4 *child = self->child;
  if (self->state != child->state) {
    child->m(self->state);
  }
  FUN_0005743c(self->child, 0, self->unk7c, 0);
  self->m(0, 0);
}
