/* HSTMATCH module=hstp_trans_main.prx start=0x000429c8 end=0x00042ab8 symbol=FUN_000429c8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag v16) corrected by an AI agent: modeled the state offsets and virtual cleanup slot; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the object and its deletion; exact match verified; names and types await human review. */
struct Obj {
  virtual ~Obj();
};
struct Element { Element(); };

typedef struct State {
  char pad00[0x19074];
  Obj *object;
  char pad19078[0x0c];
  int field19084;
  char pad19088[0x18];
  int field190a0;
  Element *field190a4;
  int *field190a8;
  int *field190ac;
} State;
extern "C" void FUN_000009e4(int *);

extern "C" void FUN_000429c8(State *self)
{
  Element *p;

  if (self->field190ac != 0) {
    FUN_000009e4(self->field190ac);
    self->field190ac = 0;
  }
  if (self->field190a8 != 0) {
    FUN_000009e4(self->field190a8);
    self->field190a8 = 0;
  }
  p = self->field190a4;
  if (p != 0) {
    delete[] p;
    self->field190a4 = 0;
  }
  if (self->object != 0) {
    delete self->object;
    self->object = 0;
  }
  self->field19084 = 0;
  self->field190a0 = 0;
}
