/* HSTMATCH module=hstp_trans_main.prx start=0x0015a7e0 end=0x0015a960 symbol=FUN_0015a7e0 lang=c++ helpers=FUN_00157280@0x00157280-0x001572ac */
/* Reconstruction by an AI agent from the disassembly (helpers= places static FUN_00157280); exact match verified; names and types await human review. */

struct ScriptPermuteCmd {
  void *vt;
  int unk4;
  signed char map[8];
};

struct ScriptPermuteCtx {
  char pad0[0x18];
  int depth;
};

extern "C" {
extern unsigned char DAT_003e9630;
extern int DAT_003e9634[32];
extern char DAT_003836b8[];
extern char DAT_003836c4[];
extern char DAT_0038381c[];
extern char DAT_003834cc[];
extern char DAT_003835d0[];
extern char DAT_0038350c[];
}

extern "C" static void FUN_00157280(...) { }

static inline void TraceIndent(ScriptPermuteCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00157280(DAT_003836b8);
    for (int i = 0; i < ctx->depth + 1; i++) {
      FUN_00157280(DAT_003836c4);
    }
  }
}

extern "C" int FUN_0015a7e0(ScriptPermuteCmd *self, ScriptPermuteCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    TraceIndent(ctx);
    FUN_00157280(DAT_0038381c, self->map[0], self->map[1], self->map[2], self->map[3],
                 self->map[4], self->map[5], self->map[6], self->map[7]);
  }
  int tmp[8];
  for (unsigned int i = 0; i < 8; i++) {
    int idx = self->map[i];
    if (idx < 0) {
      idx = (int)i;
    }
    if (idx + 8 < 0 || idx + 8 >= 32) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375);
      for (;;) {
      }
    }
    tmp[i] = DAT_003e9634[idx + 8];
  }
  for (unsigned int i = 0; i < 8; i++) {
    if ((int)i + 8 < 0 || (int)i + 8 >= 32) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375);
      for (;;) {
      }
    }
    DAT_003e9634[i + 8] = tmp[i];
  }
  return 0;
}
