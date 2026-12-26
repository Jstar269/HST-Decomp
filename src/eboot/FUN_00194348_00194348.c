/* HSTMATCH module=EBOOT.BIN start=0x00194348 end=0x001943ac symbol=FUN_00194348 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_00341730;
extern u32 DAT_00341734;
extern u32 DAT_00341738;
extern u32 DAT_0034173c;
extern u32 DAT_00341740;

/* Return 1 when all five challenge tables are loaded. */
u32 FUN_00194348(void)
{
  if (DAT_00341734 == 0) goto zero;
  if (DAT_00341730 == 0) goto zero;
  if (DAT_00341740 == 0) goto zero;
  if (DAT_0034173c == 0) goto zero;
  if (DAT_00341738 == 0) goto zero;
  return 1;
zero:
  return 0;
}
