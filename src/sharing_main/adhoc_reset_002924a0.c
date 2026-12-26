/* HSTMATCH module=hstp_trans_main.prx start=0x002924a0 end=0x00292650 symbol=FUN_002924a0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct AdhocStrBuf {
  char data[200];
} AdhocStrBuf;

typedef struct AdhocRec08 {
  int pad00[2];
  int val08; /* +0x08 */
} AdhocRec08;

typedef struct AdhocRec90 {
  int pad00;
  const char *str04; /* +0x04 */
} AdhocRec90;

typedef struct AdhocRec0c {
  char pad00[0x90];
  AdhocRec90 *p90; /* +0x90 */
  int val94;       /* +0x94 */
} AdhocRec0c;

typedef struct AdhocRec {
  int pad00;
  int flag04;      /* +0x04 */
  AdhocRec08 *p08; /* +0x08 */
  AdhocRec0c *p0c; /* +0x0c */
} AdhocRec;

typedef struct AdhocGlobal {
  char pad00[0x1414];
  float val1414; /* +0x1414 */
} AdhocGlobal;

typedef struct AdhocMatchObj {
  char pad00[0x4e8];
  char sub4e8[0x40];  /* +0x4e8 */
  char s528[0xcc];    /* +0x528 */
  char name5f4[0x30]; /* +0x5f4 */
  float f624;         /* +0x624 */
  unsigned char b628; /* +0x628 */
  char pad629[0x1f];
  char s648[0x120];   /* +0x648 */
  char s768[0x128];   /* +0x768 */
  char info890[0xb0]; /* +0x890 */
} AdhocMatchObj;

extern AdhocGlobal *DAT_003ea8e8;
extern char DAT_002d10cc[];
extern char DAT_002d10d0[];
extern char DAT_002d10d4[];
extern char DAT_003a7840[];
extern char DAT_002db0c0;
extern char DAT_002db0d4;
extern char DAT_002db108;
extern void FUN_00292650(void *);
extern void FUN_0008e894(void *);
extern void FUN_0008eadc(AdhocStrBuf *, int, int, int, int, int, int);
extern void FUN_00269ecc(void *, AdhocStrBuf *);
extern void FUN_000dbb20(AdhocStrBuf *, int);
extern AdhocRec *FUN_001991d4(int);
extern void FUN_000143b0(char *, const char *, const char *);
extern unsigned int FUN_00014a40(const char *);
extern void FUN_002918a8(const char *, ...);
extern void FUN_000149a8(char *, const char *);
extern unsigned char FUN_001ca418(float);

void FUN_002924a0(AdhocMatchObj *self)
{
  char tmp[128];
  AdhocRec *rec;
  const char *s;
  float f;

  FUN_00292650(self->sub4e8);
  FUN_0008e894(self->info890);
  {
    AdhocStrBuf b1;
    FUN_0008eadc(&b1, 0, 0, 0, 0, 0, 0);
    FUN_00269ecc(self->s528, &b1);
    FUN_000dbb20(&b1, -1);
  }
  {
    AdhocStrBuf b2;
    FUN_0008eadc(&b2, 0, 0, 0, 0, 0, 0);
    FUN_00269ecc(self->s648, &b2);
    FUN_000dbb20(&b2, -1);
  }
  {
    AdhocStrBuf b3;
    FUN_0008eadc(&b3, 0, 0, 0, 0, 0, 0);
    FUN_00269ecc(self->s768, &b3);
    FUN_000dbb20(&b3, -1);
  }
  rec = FUN_001991d4(18);
  if (rec->flag04 == 0) {
    s = DAT_002d10d4;
  } else if (rec->p08->val08 < 13) {
    s = DAT_002d10d0;
  } else if (rec->p0c->val94 < 2) {
    s = DAT_002d10cc;
  } else {
    s = rec->p0c->p90->str04;
  }
  FUN_000143b0(tmp, s, DAT_003a7840);
  if (FUN_00014a40(tmp) + 1 >= 32u) {
    FUN_002918a8(&DAT_002db108, &DAT_002db0d4, &DAT_002db0c0, 527);
    for (;;) {
    }
  }
  FUN_000149a8(self->name5f4, tmp);
  f = DAT_003ea8e8->val1414;
  self->b628 = FUN_001ca418(f);
  self->f624 = f;
}
