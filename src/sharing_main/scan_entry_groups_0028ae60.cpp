/* HSTMATCH module=hstp_trans_main.prx start=0x0028ae60 end=0x0028b248 symbol=FUN_0028ae60 lang=c++ */
/* Reconstruction by an AI agent: port of scan_entry_groups_00279b7c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Entry {
  char pad[0x60];
  signed char kind;
};

struct Pair {
  unsigned char a;
  unsigned char b;
};

struct Save {
  char pad[0x34c];
  Pair set1[640];
  unsigned char set2[640];
  unsigned char set3[640];
  unsigned char set4[640];
};

struct Obj96 {
  char data[96];
};

extern "C" {
extern void *DAT_003e1e48;
extern char *DAT_003ea8e8;
extern Save *DAT_003eb004;
int FUN_000dca08(void *, int);
Entry *FUN_000dca74(void *, int, int);
void FUN_001cd610(void *, int, int);
void FUN_001cd708(void *, int, int);
void FUN_001cd780(void *, int, int);
void FUN_001cd7f8(void *, int, int);
void FUN_002a5040(Obj96 *);
void FUN_002a5278(Obj96 *);
void FUN_002a50ec(Obj96 *, int);
}

inline unsigned char *Get1(int i)
{
  Save *s = DAT_003eb004;
  if (i >= 0 && i < 640) return &s->set1[i].a;
  return 0;
}

inline unsigned char *Get2(int i)
{
  Save *s = DAT_003eb004;
  if (i >= 0 && i < 640) return &s->set2[i];
  return 0;
}

inline unsigned char *Get3(int i)
{
  Save *s = DAT_003eb004;
  if (i >= 0 && i < 640) return &s->set3[i];
  return 0;
}

inline unsigned char *Get4(int i)
{
  Save *s = DAT_003eb004;
  if (i >= 0 && i < 640) return &s->set4[i];
  return 0;
}

extern "C" void FUN_0028ae60(int mode)
{
  int i;
  Obj96 o;

  for (i = 0; i < FUN_000dca08(DAT_003e1e48, 5); i++) {
    Entry *e = FUN_000dca74(DAT_003e1e48, 5, i);
    if (e != 0) {
      unsigned char *p = Get1(i);
      if (e->kind >= 2 && e->kind == mode && *p < 2u) {
        if (mode == 2)
          FUN_001cd610(DAT_003ea8e8 + 0x80, i, 6);
        else
          FUN_001cd610(DAT_003ea8e8 + 0x80, i, 2);
      }
    }
  }
  for (i = 0; i < FUN_000dca08(DAT_003e1e48, 1); i++) {
    Entry *e = FUN_000dca74(DAT_003e1e48, 1, i);
    if (e != 0) {
      unsigned char *p = Get2(i);
      if (e->kind >= 2 && e->kind == mode && *p < 2u) {
        if (mode == 2)
          FUN_001cd708(DAT_003ea8e8 + 0x80, i, 6);
        else
          FUN_001cd708(DAT_003ea8e8 + 0x80, i, 2);
      }
    }
  }
  for (i = 0; i < FUN_000dca08(DAT_003e1e48, 2); i++) {
    Entry *e = FUN_000dca74(DAT_003e1e48, 2, i);
    if (e != 0) {
      unsigned char *p = Get3(i);
      if (e->kind >= 2 && e->kind == mode && *p < 2u) {
        if (mode == 2)
          FUN_001cd780(DAT_003ea8e8 + 0x80, i, 6);
        else
          FUN_001cd780(DAT_003ea8e8 + 0x80, i, 2);
      }
    }
  }
  for (i = 0; i < FUN_000dca08(DAT_003e1e48, 3); i++) {
    Entry *e = FUN_000dca74(DAT_003e1e48, 3, i);
    if (e != 0) {
      unsigned char *p = Get4(i);
      if (e->kind >= 2 && e->kind == mode && *p < 2u) {
        if (mode == 2)
          FUN_001cd7f8(DAT_003ea8e8 + 0x80, i, 6);
        else
          FUN_001cd7f8(DAT_003ea8e8 + 0x80, i, 2);
      }
    }
  }
  FUN_002a5040(&o);
  FUN_002a5278(&o);
  FUN_002a50ec(&o, -1);
}
