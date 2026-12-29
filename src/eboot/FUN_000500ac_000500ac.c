/* HSTMATCH module=EBOOT.BIN start=0x000500ac end=0x00050148 symbol=FUN_000500ac lang=c99 */
/* Clone of src/sharing_main/FUN_00050988_00050988.c (hstclone.py tag u6cr2e) corrected by an AI agent (Codex, gpt-6.3-astra): type the context mode and returned halfword fields; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Info {
    char pad00[0xc];
    u16 unk0c;
    u16 unk0e;
} Info;

typedef struct Context {
    char pad00[0x18];
    Info *info;
    char pad1c[0x70];
    unsigned char mode;
} Context;

extern Info *FUN_00023a00(void *);
extern Context *FUN_00050210();

int FUN_000500ac(u32 param_1, u32 param_2, int param_3)
{
  Context *context;
  Info *ptr;
  u32 value;
  int result;
  result = 0;
  context = FUN_00050210();
  if (context != 0) {
    if (context->mode == 3) {
      ptr = context->info;
    }
    else {
      ptr = 0;
    }
    if (ptr != 0) {
      ptr = FUN_00023a00(ptr);
      if (ptr != 0) {
        value = (u32)ptr->unk0e * 8 - 1;
        value = ~value & (value + (u32)ptr->unk0c * param_3);
        result = (int)value >> 3;
        if ((int)value < 0) {
          result = (int)(value + 7) >> 3;
        }
      }
    }
  }
  return result;
}
