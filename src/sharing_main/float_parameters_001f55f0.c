/* HSTMATCH module=hstp_trans_main.prx start=0x001f55f0 end=0x001f5664 symbol=FUN_001f55f0 lang=c99 */
/* Clone of src/eboot/float_parameters_001e73d8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the mixed integer and float helper parameters and passed the pointer and float values in declared order; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/fx_page.h"

extern char DAT_00394098[];
extern u32 FUN_00066a84();
extern int FUN_001fc5ec();
extern void FUN_002268b4(void *,int,float,float);
extern void FUN_002268dc();

void FUN_001f55f0(FxPage *page)
{
  u32 handle;
  
  handle = FUN_001fc5ec();
  handle = FUN_00066a84(handle,DAT_00394098,1);
  FUN_002268dc(page->fx,page->fx_arg,0xffffffff,handle);
  FUN_002268b4(page->fx,handle,1.5f,1.0f);
}
