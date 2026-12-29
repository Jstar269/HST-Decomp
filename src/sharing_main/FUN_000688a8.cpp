/* HSTMATCH module=hstp_trans_main.prx start=0x000688a8 end=0x000688e4 symbol=FUN_000688a8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the notified object is a class pointer with its virtual slots, without int casts; exact match verified; names and types await human review. */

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
extern "C" void FUN_000688a8(Emitter *self)
{
  self->unk10 = 1;
  if (self->owner) {
    self->owner->Notify(self, 0);
  }
}
