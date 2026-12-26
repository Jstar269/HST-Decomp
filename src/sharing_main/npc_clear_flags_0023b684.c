/* HSTMATCH module=hstp_trans_main.prx start=0x0023b684 end=0x0023b838 symbol=FUN_0023b684 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_0022bd08.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern const char DAT_0039af44[];
extern const char DAT_0039aff4[];
extern const char DAT_0039afa8[];
extern void FUN_00239f10(const char *, ...);
extern void FUN_0023a8c8(int, int, int);

/* Set entries 0 through 0x15 of the object to 0. */
void FUN_0023b684(int obj)
{
  if (!(0 <= obj && obj <= 1024)) {
    FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 373);
    for (;;) {}
  }
  FUN_0023a8c8(obj,0,0);
  FUN_0023a8c8(obj,1,0);
  FUN_0023a8c8(obj,2,0);
  FUN_0023a8c8(obj,3,0);
  FUN_0023a8c8(obj,4,0);
  FUN_0023a8c8(obj,5,0);
  FUN_0023a8c8(obj,6,0);
  FUN_0023a8c8(obj,7,0);
  FUN_0023a8c8(obj,8,0);
  FUN_0023a8c8(obj,9,0);
  FUN_0023a8c8(obj,10,0);
  FUN_0023a8c8(obj,0xb,0);
  FUN_0023a8c8(obj,0xc,0);
  FUN_0023a8c8(obj,0xd,0);
  FUN_0023a8c8(obj,0xe,0);
  FUN_0023a8c8(obj,0xf,0);
  FUN_0023a8c8(obj,0x10,0);
  FUN_0023a8c8(obj,0x11,0);
  FUN_0023a8c8(obj,0x12,0);
  FUN_0023a8c8(obj,0x13,0);
  FUN_0023a8c8(obj,0x14,0);
  FUN_0023a8c8(obj,0x15,0);
}
