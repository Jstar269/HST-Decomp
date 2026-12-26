/* HSTMATCH module=hstp_trans_main.prx start=0x0017d8b4 end=0x0017d9b8 symbol=FUN_0017d8b4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct ChrInfoRec {
  int unk00;
  float val04; /* +0x04 */
} ChrInfoRec;

typedef struct ChrMgrFull {
  char pad00[0x3e8];
  ChrInfoRec *(*get_info)(int); /* +0x3e8 */
  char pad3ec[0x15c];
  int (*get_key)(int); /* +0x548 */
  char pad54c[0x0c];
  int (*get_cur_id)(struct ChrMgrFull *); /* +0x558 */
  char pad55c[0x2c];
  char out588[0x16]; /* +0x588 */
  unsigned short vals[4]; /* +0x59e */
} ChrMgrFull;

typedef struct TempBuf {
  char data[200];
} TempBuf;

extern void *DAT_003f3aac;
extern int FUN_0025df78(void *, float);
extern void FUN_000dba70(TempBuf *);
extern void FUN_00212e50(TempBuf *, int, int, int, int, int, int, int, int);
extern void FUN_000dbf2c(TempBuf *, void *);
extern void FUN_0017d9b8(ChrMgrFull *);
extern void FUN_000dbb20(TempBuf *, int);

void FUN_0017d8b4(ChrMgrFull *self, int flag)
{
  int id;
  int key;
  int rank;
  unsigned short *vals;
  TempBuf buf;

  id = self->get_cur_id(self);
  if (id != 32767 && id != 32766) {
    key = self->get_key(id);
  } else {
    key = 0;
  }
  vals = self->vals;
  rank = FUN_0025df78(DAT_003f3aac, self->get_info(id)->val04);
  FUN_000dba70(&buf);
  FUN_00212e50(&buf, id, vals[0], vals[1], vals[2], vals[3], key, rank, 0);
  FUN_000dbf2c(&buf, self->out588);
  if (flag != 0) {
    FUN_0017d9b8(self);
  }
  FUN_000dbb20(&buf, -1);
}
