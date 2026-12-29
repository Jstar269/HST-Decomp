/* HSTMATCH module=hstp_trans_main.prx start=0x0023160c end=0x002316a8 symbol=FUN_0023160c lang=c99 */
/* Clone of src/eboot/FUN_00222098.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent: supplied missing sub->fc float argument to FUN_000f3750, corrected byte flag type and float compare polarity; readability pass; exact match verified; names and types await human review. */

#define CELL_COUNT 16

typedef struct Sprite {
  char pad[8];
  int width;  /* 0x8 */
  int height; /* 0xc */
} Sprite;

typedef struct Cell {
  unsigned char shown; /* 0x00 */
  char pad01[3];
  Sprite *sprite;      /* 0x04 */
  char pad08[4];
  float alpha;         /* 0x0c */
  float unk10;         /* 0x10 */
  float unk14;         /* 0x14 */
  int unk18;           /* 0x18 */
  int unk1c;           /* 0x1c */
  char pad20[0x10];
} Cell;                /* size 0x30 */

typedef struct CellTable {
  char pad00[0x20];
  Cell cell[CELL_COUNT]; /* 0x20 */
} CellTable;

extern void FUN_000f3750(float, float, float, float, float, float, float, float, float, Sprite *, int);

/* Draw every visible cell that has a positive alpha. */
void FUN_0023160c(CellTable *table)
{
  int i;

  for (i = 0; i < CELL_COUNT; i++) {
    if (table->cell[i].shown != 0 && table->cell[i].alpha > 0.0f) {
      Sprite *sprite = table->cell[i].sprite;
      FUN_000f3750((float)table->cell[i].unk18, (float)table->cell[i].unk1c, table->cell[i].alpha, table->cell[i].unk14, table->cell[i].unk10, 0.0f, 0.0f, (float)sprite->width, (float)sprite->height, sprite, 0xffff);
    }
  }
}
