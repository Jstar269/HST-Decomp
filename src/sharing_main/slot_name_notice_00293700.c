/* HSTMATCH module=hstp_trans_main.prx start=0x00293700 end=0x00293a38 symbol=FUN_00293700 lang=c99 */
/* Reconstruction by an AI agent: port of slot_name_notice_00282214.c from the other module, addresses and asserts taken from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. Matching idiom: the id-reset loop walks an int pointer from the owner base (MATCH-PENDING matching idiom: table offset added at each store). */
#define DAT_002c0e20 DAT_002d10d4
#define DAT_002c0e1c DAT_002d10d0
#define DAT_002c0e18 DAT_002d10cc
#include "hst/types.h"
#include "hst/text_bank_lookup.h"

typedef struct SlotState {
  int ids[4];               /* 0x000 */
  int unk10;                /* 0x010 */
  u8 unk14;                 /* 0x014 */
  char pad15[3];
  char unk18[0x28];         /* 0x018 */
  char unk40[0xcc];         /* 0x040 */
  char name[0x28];          /* 0x10c */
  int link;                 /* 0x134 */
  char pad138[0x148 - 0x138];
  char unk148[0x10];        /* 0x148 */
  char unk158[8];           /* 0x158 */
  char unk160[0xcc];        /* 0x160 */
  u8 unk22c;                /* 0x22c */
  char pad22d[0x280 - 0x22d];
  char unk280[0xcc];        /* 0x280 */
  u8 unk34c;                /* 0x34c */
  char pad34d[0x458 - 0x34d];
} SlotState;

typedef struct Entry {
  char pad0[0xf8];
  char name[0x20];          /* 0x0f8 */
  char pad118[0x458 - 0x118];
} Entry;

typedef struct Owner {
  u8 unk0;
  u8 unk1;                  /* 0x001 */
  char pad2[0x90 - 2];
  u8 present[0x940 - 0x90]; /* 0x090 */
  SlotState slot[4];        /* 0x940 */
  char pad1aa0[0x1ab4 - 0x1aa0];
  Entry entries[4];         /* 0x1ab4 */
  char pad2c14[0x34d4 - 0x2c14];
  char text[0x400];         /* 0x34d4 */
  u8 busy;                  /* 0x38d4 */
} Owner;

typedef struct SlotView {
  char pad000[0x940];
  SlotState s;
} SlotView;

extern char *DAT_003e1e04;
extern char *DAT_003ea8e8;
extern void *DAT_003ea8ec;
extern int FUN_00014a40(const char *);
extern char *FUN_000149a8(char *, const char *);
extern int FUN_000143b0(char *, const char *, ...);
extern void FUN_002918e4(char *text, int b, int c, char *d);
extern int FUN_000bf018(void *, void *);
extern int FUN_000c0e5c(void *, int);
extern int FUN_000c0e74(void *, int);
extern void FUN_000c0c80(void *, int);
extern TextBank *FUN_001991d4(int);
extern void FUN_0011e940(void *, int, char *, int, int);
extern void FUN_0008e860(void *);
extern void FUN_0008ea40(void *);
extern void *FUN_0008e830(void *, void *);
extern void *FUN_0008e818(void *, void *);

extern const char DAT_003a7734[], DAT_003a77ac[], DAT_003a7774[];
extern void FUN_002918a8(const char *, ...);

static inline u8 Check(Owner *self, int link)
{
  u8 r = 1;
  if (self->present[link] == 0 && FUN_000bf018(DAT_003e1e04, DAT_003e1e04 + 0x3e) >= 0)
    r = 0;
  return r;
}

void FUN_00293700(Owner *self, int idx)
{
  char buf[24];
  int link;
  int show;

  if (self->busy != 0)
    return;
  link = self->slot[idx].link;
  if (link < 0) {
    char *nm = self->slot[idx].name;
    if (FUN_00014a40(nm) != 0)
      FUN_000149a8(buf, nm);
    else
      buf[0] = 0;
  } else {
    FUN_000149a8(buf, self->entries[link].name);
  }
  if (link >= 0) {
    show = Check(self, link);
  } else {
    show = FUN_000bf018(DAT_003e1e04, DAT_003e1e04 + 0x3e) < 0;
  }
  if (show) {
    if (FUN_00014a40(buf) != 0) {
      int a = FUN_000c0e5c(DAT_003e1e04, idx);
      FUN_002918e4(self->text, a, FUN_000c0e74(DAT_003e1e04, idx), buf);
    } else {
      FUN_002918e4(self->text, 1, 0, buf);
    }
    self->busy = 1;
  } else {
    if (self->unk1 != 0) {
      if (FUN_00014a40(buf) != 0) {
        int a = FUN_000c0e5c(DAT_003e1e04, idx);
        FUN_002918e4(self->text, a, FUN_000c0e74(DAT_003e1e04, idx), buf);
      }
    } else {
      if (FUN_00014a40(buf) != 0) {
        if (!self->text) { FUN_002918a8(DAT_003a7734, DAT_003a77ac, DAT_003a7774, 294); for (;;) {} }
        FUN_000143b0(self->text, TextGet(FUN_001991d4(0x11), 16, 14), buf);
        FUN_0011e940(DAT_003ea8ec, 6, self->text, 0, 0);
      }
    }
    self->busy = 0;
    if (self->unk1 != 0)
      self->busy = 1;
  }
  FUN_000c0c80(DAT_003e1e04, idx);
  {
    u32 k = 0;
    int *q = (int *)((char *)self + idx * (int)sizeof(SlotState));
    do {
      k++;
      *(q + 0x940 / sizeof(int)) = -1;
      q++;
    } while (k < 4);
  }
  self->slot[idx].unk10 = -1;
  self->slot[idx].unk14 = 0;
  FUN_0008e860(self->slot[idx].unk18);
  FUN_0008ea40(self->slot[idx].unk40);
  self->slot[idx].name[0] = 0;
  FUN_0008ea40(self->slot[idx].unk160);
  FUN_0008ea40(self->slot[idx].unk280);
  self->slot[idx].unk22c = 0;
  self->slot[idx].unk34c = 0;
  FUN_0008e830(self->slot[idx].unk148, DAT_003ea8e8 + 4);
  FUN_0008e818(self->slot[idx].unk158, DAT_003ea8e8 + 0x18);
}
