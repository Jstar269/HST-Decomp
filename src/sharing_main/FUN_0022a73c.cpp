/* HSTMATCH module=hstp_trans_main.prx start=0x0022a73c end=0x0022a77c symbol=FUN_0022a73c lang=c++ */
/* Clone of src/eboot/FUN_0021b1c8.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the part is a class pointer, without casts; exact match verified; names and types await human review. */

struct PanePart {
  virtual void v0();
  virtual void SetHidden(int hidden);
};

struct Unk_0022a73c {
  char pad00[0x5c];
  unsigned char hidden;       /* 0x5c */
  char pad5d[0x78 - 0x5d];
  PanePart *part;             /* 0x78 */
};

extern "C" void FUN_00108f54(Unk_0022a73c *self, int hidden);

/* Shows the pane and the part at 0x78 again. */
extern "C" void FUN_0022a73c(Unk_0022a73c *self)
{
  FUN_00108f54(self, 0);
  self->hidden = 0;
  self->part->SetHidden(0);
}
