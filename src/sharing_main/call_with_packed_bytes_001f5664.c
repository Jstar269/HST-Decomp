/* HSTMATCH module=hstp_trans_main.prx start=0x001f5664 end=0x001f56ec symbol=FUN_001f5664 lang=c99 */
/* Clone of src/eboot/call_with_packed_bytes_001e744c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/fx_page.h"

extern int FUN_001fc5ec();
extern int FUN_00066a84(int, const char *, int);
extern void FUN_002268dc(void *, unsigned, int, int);
extern char DAT_003940a4[];

void FUN_001f5664(FxPage *page)
{
  int fx_arg = page->fx_arg;
  /* pack the four tint bytes as 0xAABBGGRR */
  unsigned tint = (unsigned)page->tint_a << 24 |
                  (unsigned)page->tint_b << 16 |
                  (unsigned)page->tint_g << 8 |
                  (unsigned)page->tint_r;
  int handle = FUN_001fc5ec();
  handle = FUN_00066a84(handle, DAT_003940a4, 1);
  FUN_002268dc(page->fx, tint, fx_arg, handle);
}
