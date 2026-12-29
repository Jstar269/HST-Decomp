/* HSTMATCH module=EBOOT.BIN start=0x0021b1c8 end=0x0021b208 symbol=FUN_0021b1c8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the part is a class pointer, without casts; exact match verified; names and types await human review. */

struct PanePart {
  virtual void v0();
  virtual void SetHidden(int hidden);
};

struct Unk_0021b1c8 {
  char pad00[0x5c];
  unsigned char hidden;       /* 0x5c */
  char pad5d[0x78 - 0x5d];
  PanePart *part;             /* 0x78 */
};

extern "C" void FUN_00103628(Unk_0021b1c8 *self, int hidden);

/* Shows the pane and the part at 0x78 again. */
extern "C" void FUN_0021b1c8(Unk_0021b1c8 *self)
{
  FUN_00103628(self, 0);
  self->hidden = 0;
  self->part->SetHidden(0);
}
