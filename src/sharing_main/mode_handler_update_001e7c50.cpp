/* HSTMATCH module=hstp_trans_main.prx start=0x001e7c50 end=0x001e7d1c symbol=FUN_001e7c50 lang=c++ */
/* Clone of src/eboot/mode_handler_update_001d9b98.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/FUN_001d9b98.cpp, corrected against the disassembly; exact match verified; names and types await human review. */

/* A mode object: a ready flag, the current mode and a handle; virtual slot 8 asks whether the default update should run. */
struct ModeHandler {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual int WantsUpdate();
  char pad04[0x54 - 4];
  unsigned char ready;  /* 0x54 */
  char pad55[0x5c - 0x55];
  int mode;             /* 0x5c */
  char pad60[0x84 - 0x60];
  int handle84;         /* 0x84 passed to the busy test of mode 7 */
};

extern "C" {
extern int DAT_003f3994;
int FUN_002b16e4(int handle);
void FUN_00243d48(int object);
void FUN_00108aec(ModeHandler *self);
}

/* Per-frame update: nothing while not ready, while mode 7 is busy or in mode 3; modes 5 to 8 update the global
   object, the others update this one when it asks for it. */
extern "C" void FUN_001e7c50(ModeHandler *self)
{
  if (!self->ready)
    return;
  if ((self->mode == 7 && FUN_002b16e4(self->handle84) != 0) || self->mode == 3)
    return;
  switch (self->mode) {
  case 5:
  case 7:
  case 6:
  case 8:
    FUN_00243d48(DAT_003f3994);
    break;
  default:
    if (self->WantsUpdate())
      FUN_00108aec(self);
    break;
  }
}
