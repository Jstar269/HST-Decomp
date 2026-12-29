/* HSTMATCH module=EBOOT.BIN start=0x00067454 end=0x00067490 symbol=FUN_00067454 lang=c++ */
/* Clone of src/sharing_main/FUN_000688a8.cpp (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the notified object is a class pointer with its virtual slots, without int casts; exact match verified; names and types await human review. */

struct Emitter;

struct EmitterOwner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Notify(Emitter *emitter, int event);
};

struct Emitter {
  char pad00[8];
  EmitterOwner *owner;        /* 0x08 */
  char pad0c[4];
  unsigned char unk10;        /* 0x10 */
};

/* Sets the flag and tells the owner. */
extern "C" void FUN_00067454(Emitter *self)
{
  self->unk10 = 1;
  if (self->owner) {
    self->owner->Notify(self, 0);
  }
}
