/* HSTMATCH module=EBOOT.BIN start=0x00059174 end=0x0005922c symbol=FUN_00059174 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): walk two 52-byte animation tracks, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
struct AnimTrack {
  char pad00[0x18];
  float value;
  float step;
  char pad20[0x14];
};

struct Obj {
  char pad00[0xec];
  unsigned char active;
  char paded[3];
  AnimTrack tracks[2];
  int first;
  int last;
  int Limit() const { return last; }
};

extern "C" void FUN_00058748(float, Obj *, int, unsigned char);

extern "C" void FUN_00059174(Obj *self)
{
  unsigned char flag = 0;
  for (int i = self->first; i <= self->last; i++) {
    FUN_00058748(self->tracks[i].value, self, i, self->active);
    if (self->tracks[i].step != 0.0f) {
      flag = 1;
      self->tracks[i].value += self->tracks[i].step;
    }
  }
  self->active = flag;
}
