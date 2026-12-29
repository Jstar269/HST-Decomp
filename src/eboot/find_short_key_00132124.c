/* HSTMATCH module=EBOOT.BIN start=0x00132124 end=0x00132180 symbol=FUN_00132124 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): search ScanSlot records by signed ID with the original 224-row bound; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"

extern ScanSlot DAT_0033b584[];

ScanSlot *FUN_00132124(int key, int *out)
{
  ScanSlot *result = 0;
  int i = 0;
  ScanSlot *p = DAT_0033b584;
  for (;;)
  {
    if (key == p->id)
    {
      result = DAT_0033b584 + i;
      if (out != 0)
        *out = i;
      break;
    }
    i++;
    p++;
    if (i >= 0xe0) break;
  }
  return result;
}
