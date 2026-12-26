/* HSTMATCH module=EBOOT.BIN start=0x000baac8 end=0x000bab10 symbol=FUN_000baac8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
extern u8 DAT_002d4f98[];
extern u8 DAT_002d4fc0[];
extern void FUN_000ba3ac();
extern int FUN_002b7dc0(void);

/* Shuts the ad-hoc matching library down and logs the outcome; returns 1 on success. */
bool FUN_000baac8(void)
{
  int result;

  result = FUN_002b7dc0();
  if (result < 0) {
    FUN_000ba3ac(DAT_002d4f98,result);
    return 0;
  }
  FUN_000ba3ac(DAT_002d4fc0);
  return 1;
}
