/* HSTMATCH module=hstp_trans_main.prx start=0x00169efc end=0x0016a148 symbol=FUN_00169efc lang=c99 */
/* Reconstruction by an AI agent: port of FUN_0015d960_0015d960.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_00384184;

/* Global manager: only its phase word is used here. */
typedef struct Manager {
  char pad0[0x14];
  int phase;  /* 0x14 */
} Manager;

/* First of the two objects the state machine starts and polls for a level of 0.0f. */
typedef struct ObjA {
  char pad0[0xc];
  union { float level; u32 bits; } value;  /* 0xc */
  char pad10[0x52 - 0x10];
  u8 unk52;     /* 0x52 */
} ObjA;

/* Second object; its level is polled the same way. */
typedef struct ObjB {
  char pad0[8];
  float level;  /* 0x8 */
} ObjB;

extern ObjA * DAT_003daec4;
extern Manager * DAT_003e9738;
extern u32 DAT_003ea914;
extern u8 DAT_003f39a8;
extern ObjB * DAT_003f3b50;
extern u8 DAT_003eaad8;
extern void FUN_00047ce8();
extern void FUN_000647e0(float, void *, int);
extern void FUN_001666f0();

extern int FUN_0019cf34();
extern void FUN_001c2130(float, void *);
extern void FUN_00244258();
extern void FUN_002a46d4(float, void *, int);

typedef struct Object {
  char pad0[0x3c];
  int state;    /* 0x3c */
  int timer;    /* 0x40 frames left before the fade-out state ends */
  char pad1[4];
  unsigned char flag;  /* 0x48 selects which of the two objects is used */
  char pad2[9];
  unsigned char unk52;
} Object;

void FUN_00169efc(Object *self)
{
  int value;

  FUN_001666f0(DAT_003e9738);
  if (DAT_003e9738->phase == 8) {
    value = self->state;
    switch (value) {
    case 0:
    case 1:
    case 2:
      FUN_00047ce8();
      break;
    case 3:
      FUN_00244258(&DAT_003f39a8,0x20);
      break;
    case 4:
      self->flag = 0;
      if (self->flag != 0) {
        FUN_002a46d4(65534.0f,DAT_003f3b50,0);
      }
      else {
        FUN_000647e0(65534.0f,DAT_003daec4,0xf);
      }
      FUN_001c2130(0.5f,&DAT_003eaad8);
      DAT_003e9738->phase = 4;
      break;
    }
  }
  value = self->timer;
  if (value > 0) {
    self->timer = value + -1;
    if (value + -1 <= 0) {
      switch (self->state) {
      case 4:
        DAT_003e9738->phase = 8;
        FUN_00244258(&DAT_003f39a8,DAT_00384184);
        ObjA *obj = DAT_003daec4;
        obj->value.bits = 0;
        obj->unk52 = 0;
        break;
      }
    }
  }
  else if ((DAT_003e9738->phase == 3) && (value = FUN_0019cf34(DAT_003ea914), value != 0)) {
    self->timer = 5;
  }
  if (DAT_003e9738->phase == 5) {
    DAT_003e9738->phase = 3;
    self->timer = 5;
  }
  if (DAT_003e9738->phase == 4) {
    if (self->flag != 0) {
      if (DAT_003f3b50->level == 0.0f) {
        DAT_003e9738->phase = 5;
      }
    } else if (DAT_003daec4->value.level == 0.0f) {
      DAT_003e9738->phase = 5;
    }
  }
}
