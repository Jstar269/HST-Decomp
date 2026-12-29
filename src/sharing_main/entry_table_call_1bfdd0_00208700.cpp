/* HSTMATCH module=hstp_trans_main.prx start=0x00208700 end=0x002087cc symbol=FUN_00208700 lang=c++ */
/* Clone of src/eboot/entry_table_call_1bfdd0_001fa018.cpp (hstclone.py tag c17b07b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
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

extern "C" void FUN_001cdd24(int ctx, int kind, int count, int mode);

/* Hands each of the ten ranks to FUN_001cdd24. */
extern "C" void FUN_00208700(PrizeScene *self, int ctx)
{
  int i;

  for (i = 0; i < RANK_COUNT; i++) {
    if (self->IsSelect(i)) {
      if (self->rank[i].val == 1)
        FUN_001cdd24(ctx, self->rank[i].kind, 5, 0);
      else if (self->rank[i].val == 2)
        FUN_001cdd24(ctx, self->rank[i].kind, 10, 0);
      else
        FUN_001cdd24(ctx, self->rank[i].kind, 1, 0);
    } else {
      FUN_001cdd24(ctx, self->rank[i].kind, self->rank[i].val, 4);
    }
  }
}
