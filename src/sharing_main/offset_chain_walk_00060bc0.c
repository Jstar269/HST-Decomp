/* HSTMATCH module=hstp_trans_main.prx start=0x00060bc0 end=0x00060cac symbol=FUN_00060bc0 lang=c99 data=0x00376e78 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): name the first picture header for each TIM2 alignment; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x00376e78-0x00376ea5) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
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

PictureHeader *FUN_00060bc0(Table *t, int idx)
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
