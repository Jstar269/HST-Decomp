/* HSTMATCH module=hstp_trans_main.prx start=0x002b56a8 end=0x002b59ec symbol=FUN_002b56a8 lang=c++ */
/* Clone of src/eboot/screen_setup_texts_002a5f18.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
enum { TEXT_COUNT = 14, TEXT_SIZE = 0x80 };

struct Model {
  char pad[0x24];
  int f24, f28;
};
struct Item {
  char pad[0xf8];
  char *name;
  char pad_fc[0x3c];
  int flag;
};
struct Screen {
  char pad0[0xb8];
  Model *model_b8;                   /* 0xb8 */
  char padbc[0x11c - 0xbc];
  Model *model_11c;                  /* 0x11c */
  char pad120[0x140 - 0x120];
  Item *items[TEXT_COUNT];           /* 0x140: item i shows text[i] */
  void *unk178;                      /* 0x178 */
  char pad17c[1];
  char text[TEXT_COUNT][TEXT_SIZE];  /* 0x17d */
  char pad87d[7];
  int unk884;                        /* 0x884 */
  char pad888[0x1558 - 0x888];
  unsigned char unk1558;             /* 0x1558 */
  char pad1559[0x16fc - 0x1559];
  int unk16fc;                       /* 0x16fc */
};

/* Global data block; only the history list inside it is used here. */
struct DataBlock {
  char pad00[0x87128];
  char history[4]; /* 0x87128 first bytes of the list */
};

extern "C" {
extern DataBlock *DAT_003ea8e8;
extern int DAT_003a9ee4;
extern int DAT_003aa010;
extern char DAT_003aa0d4[];
void FUN_00111aa4(void *, int, int);
void FUN_002b6160(void *, int);
int FUN_002be968(char *);
char *FUN_0020d1e0(int, int, int);
void FUN_000143b0(char *, char *, ...);
void FUN_002be970(char *, int *, int *);
int FUN_002bea30(char *);
void FUN_000149a8(char *, char *);
float FUN_002bea40(char *);
float FUN_002bea6c(char *);
int FUN_002bea98(char *);
int FUN_002beaa0(char *);
char *FUN_002be918(char *);
float FUN_002be938(char *);
int FUN_002be928(char *);
int FUN_002be948(char *);
int FUN_002be950(char *);
int FUN_002be958(char *);
void FUN_002b497c(int, char *, char *);
void FUN_002b59ec(void *);
void FUN_002b55cc(void *, int);
void FUN_00113a50();

void FUN_002b56a8(Screen *self)
{
  char *stats;
  int n;
  int val_a, val_b;
  int v;
  float f;
  int p, q, r, rem;
  Model *m;

  stats = DAT_003ea8e8->history;
  self->unk1558 = 0;
  self->unk884 = 9;
  FUN_00111aa4(self->unk178, self->unk884, 2);
  FUN_002b6160(self, self->unk884);
  v = FUN_002be968(stats);
  FUN_000143b0(self->text[1], FUN_0020d1e0(0x13, 0xd, 3), v);
  val_a = 0;
  val_b = 0;
  FUN_002be970(stats, &val_a, &val_b);
  FUN_000143b0(self->text[2], FUN_0020d1e0(0x13, 0xd, 2), val_a, val_b);
  FUN_000149a8(self->text[3], FUN_0020d1e0(0xe, 1, FUN_002bea30(stats)));
  v = (int)(100.0f * FUN_002bea40(stats));
  FUN_000143b0(self->text[4], FUN_0020d1e0(0x13, 0xd, 0), v);
  v = (int)(100.0f * FUN_002bea6c(stats));
  FUN_000143b0(self->text[5], FUN_0020d1e0(0x13, 0xd, 0), v);
  p = FUN_002bea98(stats);
  q = FUN_002beaa0(stats);
  rem = FUN_002beaa0(stats) % 10;
  FUN_000149a8(self->text[6], FUN_0020d1e0(0xc, 0, p));
  FUN_000149a8(self->text[7], FUN_0020d1e0(0xd, 1, q));
  r = DAT_003a9ee4 + p;
  m = self->model_b8;
  m->f24 = r;
  m->f28 = r;
  if (q != 0 && q != 500) {
    self->unk16fc = rem;
  } else {
    self->unk16fc = -1;
  }
  FUN_000149a8(self->text[8], FUN_002be918(stats));
  f = FUN_002be938(stats);
  n = FUN_002be928(stats);
  FUN_000143b0(self->text[9], DAT_003aa0d4, (double)f);
  r = DAT_003aa010 + n;
  m = self->model_11c;
  m->f24 = r;
  m->f28 = r;
  v = FUN_002be948(stats);
  FUN_000143b0(self->text[10], FUN_0020d1e0(0x13, 0xd, 1), v);
  v = FUN_002be950(stats);
  FUN_000143b0(self->text[11], FUN_0020d1e0(0x13, 0xd, 1), v);
  FUN_002b497c(FUN_002be958(stats), self->text[12], self->text[13]);
  FUN_002b59ec(self);
  {
    int i = 0;
    do {
      Item *it = self->items[i];
      it->name = self->text[i];
      it->flag = 1;
      FUN_00113a50();
      i++;
    } while (i < TEXT_COUNT);
  }
  FUN_002b55cc(self, 0);
}
}
