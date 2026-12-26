/* HSTMATCH module=EBOOT.BIN start=0x001fa0e4 end=0x001fa23c symbol=FUN_001fa0e4 lang=c99 */
/* Clone of src/sharing_main/prize_submit_stats_002087cc.c (hstclone.py tag c1222b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct PrizeStatEntry {
  int w00; /* +0x00 */
  int w04; /* +0x04 */
  int w08; /* +0x08 */
  int w0c; /* +0x0c */
  int w10; /* +0x10 */
  int w14; /* +0x14 */
  int w18; /* +0x18 */
  int w1c; /* +0x1c */
  int w20; /* +0x20 */
  int w24; /* +0x24 */
  int w28; /* +0x28 */
  int w2c; /* +0x2c */
  int w30; /* +0x30 */
  int w34; /* +0x34 */
  int w38; /* +0x38 */
  int w3c; /* +0x3c */
  int w40; /* +0x40 */
  int w44; /* +0x44 */
  int w48; /* +0x48 */
  int w4c; /* +0x4c */
  int w50; /* +0x50 */
  int w54; /* +0x54 */
  int w58; /* +0x58 */
} PrizeStatEntry; /* 0x5c (92) bytes */

typedef struct PrizeStatBlock {
  char pad00[0x18];
  PrizeStatEntry entries[4]; /* +0x18 */
  char pad188[0x08];
  int w190; /* +0x190 */
  int w194; /* +0x194 */
  int w198; /* +0x198 */
  int w19c; /* +0x19c */
  int w1a0; /* +0x1a0 */
  int w1a4; /* +0x1a4 */
  int w1a8; /* +0x1a8 */
  int w1ac; /* +0x1ac */
  int w1b0; /* +0x1b0 */
  int w1b4; /* +0x1b4 */
  int w1b8; /* +0x1b8 */
  int arr1bc; /* +0x1bc */
} PrizeStatBlock;

typedef struct PrizeObj {
  char pad00[0x54];
  PrizeStatBlock stats; /* +0x54 */
  char pad214[0x3cc - 0x214];
  int idx; /* +0x3cc */
  char pad3d0[0x5a8 - 0x3d0];
  unsigned char b5a8; /* +0x5a8 */
  char pad5a9[0x5bd - 0x5a9];
  unsigned char b5bd; /* +0x5bd */
} PrizeObj;

typedef struct PrizeRankRec {
  char pad00[0x0a];
  short rank; /* +0x0a */
} PrizeRankRec;

typedef struct PrizeTarget {
  char pad00[0x1378];
  char out1378; /* +0x1378 */
} PrizeTarget;

extern unsigned char DAT_003417cc;
extern void *DAT_0034a7ec;
extern PrizeRankRec *FUN_0027edbc(void *, int);
extern void FUN_001bda24(char *, int, int, int, int, int, int, int,
                         int, int, int, int, int, int, int, int,
                         int, int, int, int, int, int, int, int,
                         int, int, int, int, int, int, int *);

void FUN_001fa0e4(PrizeObj *self, PrizeTarget *dst)
{
  PrizeStatBlock *blk = &self->stats;
  PrizeStatEntry *e = &blk->entries[self->idx];
  PrizeRankRec *rec = FUN_0027edbc(DAT_0034a7ec, DAT_003417cc);
  int rank = 0;
  if (rec != 0) {
    rank = rec->rank;
  }

  FUN_001bda24(&dst->out1378, self->b5bd, self->b5a8, rank,
               blk->w190, e->w08, e->w0c, blk->w194,
               blk->w198, blk->w19c, blk->w1a0, blk->w1a4, blk->w1a8,
               e->w2c, e->w28, e->w38, e->w3c, e->w40,
               e->w18, e->w1c, e->w20, e->w24,
               blk->w1ac, blk->w1b0, e->w14, blk->w1b4,
               e->w54, e->w58, e->w50, blk->w1b8, &blk->arr1bc);
}
