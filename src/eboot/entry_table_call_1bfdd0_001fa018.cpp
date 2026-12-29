/* HSTMATCH module=EBOOT.BIN start=0x001fa018 end=0x001fa0e4 symbol=FUN_001fa018 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed ranks and IsSelect; exact match verified; names and types await human review. */
enum { RANK_COUNT = 10, RANK_KIND_SELECT = 12 /* kind whose val is mapped to 5, 10 or 1 */ };

typedef struct Rank {
  int kind;
  int val;
  int unk08;

} Rank;

typedef struct PrizeScene {
  char pad0000[0x12e0];
  Rank rank[RANK_COUNT];    /* 0x12e0 */

  bool IsSelect(int i) const { return rank[i].kind == RANK_KIND_SELECT; }
} PrizeScene;

extern "C" void FUN_001bfdd0(int ctx, int kind, int count, int mode);

/* Hands each of the ten ranks to FUN_001bfdd0. */
extern "C" void FUN_001fa018(PrizeScene *self, int ctx)
{
  int i;

  for (i = 0; i < RANK_COUNT; i++) {
    if (self->IsSelect(i)) {
      if (self->rank[i].val == 1)
        FUN_001bfdd0(ctx, self->rank[i].kind, 5, 0);
      else if (self->rank[i].val == 2)
        FUN_001bfdd0(ctx, self->rank[i].kind, 10, 0);
      else
        FUN_001bfdd0(ctx, self->rank[i].kind, 1, 0);
    } else {
      FUN_001bfdd0(ctx, self->rank[i].kind, self->rank[i].val, 4);
    }
  }
}
