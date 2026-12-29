/* HSTMATCH module=hstp_trans_main.prx start=0x001d61c4 end=0x001d6284 symbol=FUN_001d61c4 lang=c99 */
/* Clone of src/eboot/FUN_001c7d30_001c7d30.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: inverted readiness guards and typed float/pointer helper arguments; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Setup {
  char pad00[0xc4];
  u32 unkc4;       /* 0xc4 */
  u32 unkc8;       /* 0xc8 */
  char padcc[0xd4 - 0xcc];
  u32 unkd4;       /* 0xd4 */
  u32 unkd8;       /* 0xd8 */
  u32 unkdc;       /* 0xdc */
  u8 unke0;        /* 0xe0 */
  char pade1;
  u8 unke2;        /* 0xe2 */
} Setup;

/* Global object; only the member at 0x1320 is used here. */
typedef struct EventHost {
  char pad00[0x1320];
  char unk1320[4]; /* 0x1320 */
} EventHost;

extern EventHost * DAT_003e48b4;
extern char DAT_00392770[];
extern char DAT_003eaad8[];
extern char * FUN_00014d64();
extern void FUN_001c28a4(float,void *);
extern void FUN_001c1984(float,void *);
extern u32 FUN_00298b14();
extern u32 FUN_00298b5c();

void FUN_001d61c4(Setup *self,u32 a,u32 b,u32 c, u8 flag)
{
  int result;
  
  self->unkd4 = a;
  self->unkd8 = b;
  self->unkdc = c;
  self->unke2 = flag;
  if (DAT_003e48b4 != 0) {
    result = FUN_00298b14(DAT_003e48b4->unk1320);
    if (result != 0) {
      result = FUN_00298b5c(DAT_003e48b4->unk1320);
      if (result != 0) {
        result = (int)(FUN_00014d64(result,DAT_00392770));
        self->unke0 = result != 0;
      }
    } else {
      self->unke0 = 0;
    }
  } else {
    self->unke0 = 0;
  }
  FUN_001c28a4(0.2f,DAT_003eaad8);
  FUN_001c1984(0.2f,DAT_003eaad8);
  self->unkc4 = 3;
  self->unkc8 = 0;
}
