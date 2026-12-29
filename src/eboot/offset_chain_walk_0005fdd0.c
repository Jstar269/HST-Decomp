/* HSTMATCH module=EBOOT.BIN start=0x0005fdd0 end=0x0005febc symbol=FUN_0005fdd0 lang=c99 data=0x002d1028 */
/* Clone of src/sharing_main/offset_chain_walk_00060bc0.c (hstclone.py tag s10170158a1r1e) corrected by an AI agent (Codex, gpt-6.3-astra): name the first picture header for each TIM2 alignment; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d1028-0x002d1055) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
extern void FUN_00012ad0();

typedef struct PictureHeader {
  int totalSize;
} PictureHeader;

typedef struct {
  char pad0[5];
  unsigned char wide;
  unsigned short count;
  char pad08[8];
  PictureHeader first;
  char pad14[0x6c];
  PictureHeader firstWide;
} Table;

PictureHeader *FUN_0005fdd0(Table *t, int idx)
{
  PictureHeader *p;
  int i;

  if (idx >= t->count) {
    FUN_00012ad0("Tim2GetPictureHeader: Illegal image no.(%d)\n");
    return 0;
  }
  if (t->wide == 0) {
    p = &t->first;
  } else {
    p = &t->firstWide;
  }
  for (i = 0; i < idx; i++) {
    p = (PictureHeader *)((char *)p + p->totalSize);
  }
  return p;
}
