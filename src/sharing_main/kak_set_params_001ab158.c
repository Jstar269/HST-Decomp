/* HSTMATCH module=hstp_trans_main.prx start=0x001ab158 end=0x001ab280 symbol=FUN_001ab158 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct KakSlot {
  unsigned char unk00;
  unsigned char val01;
  unsigned char unk02;
} KakSlot;

typedef struct KakData {
  short f00; /* +0x00 */
  short f02; /* +0x02 */
  short f04; /* +0x04 */
  short f06; /* +0x06 */
  short f08; /* +0x08 */
  short f0a; /* +0x0a */
  unsigned char c0c; /* +0x0c */
  unsigned char c0d; /* +0x0d */
  unsigned char c0e; /* +0x0e */
  char pad0f[0x6d];
  unsigned char f7c; /* +0x7c */
  KakSlot slots[1]; /* +0x7d (stride 3) */
} KakData;

typedef struct KakObj {
  int pad00;
  KakData *data; /* +0x04 */
  char pad08[0x08];
  char name[32]; /* +0x10 */
} KakObj;

typedef struct KakPreset {
  char pad00[0x0c];
  unsigned char c0c; /* +0x0c */
  unsigned char c0d; /* +0x0d */
} KakPreset;

extern char DAT_003893a0;
extern char DAT_003893d4;
extern char DAT_00389400;
extern char DAT_00389418;
extern unsigned int FUN_00014a40(const char *);
extern void FUN_000149a8(char *, const char *);
extern void FUN_001aabec(const char *, ...);
extern KakPreset *FUN_0019fc84(int);

void FUN_001ab158(KakObj *self, int a1, int a2, int a3, int t0, int t1, int t2, int t3,
                  int arg8, int arg9, const char *arg10)
{
  if (self->data != 0) {
    self->data->f00 = (short)a1;
    self->data->f02 = (short)a2;
    self->data->f04 = (short)a3;
    self->data->f06 = (short)t0;
    self->data->f08 = (short)t1;
    self->data->f0a = (short)t2;
    self->data->slots[arg9].unk00 = (unsigned char)t3;
    self->data->f7c = (unsigned char)arg8;
  }
  if (arg10 != 0) {
    if (FUN_00014a40(arg10) >= 31) {
      FUN_001aabec(&DAT_003893a0, &DAT_00389400, &DAT_003893d4, 731);
      for (;;) {
      }
    }
    FUN_000149a8(self->name, arg10);
  } else {
    FUN_000149a8(self->name, &DAT_00389418);
  }
  if (a1 >= 0 && a1 < 15) {
    KakPreset *preset = FUN_0019fc84(a1);
    self->data->c0e = 3;
    self->data->c0c = preset->c0c;
    self->data->c0d = preset->c0d;
  }
}
