/* HSTMATCH module=hstp_trans_main.prx start=0x0013d6dc end=0x0013d738 symbol=FUN_0013d6dc lang=c99 */
/* Clone of src/eboot/find_short_key_00132124.c (hstclone.py tag lnmc): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): search ScanSlot records by signed ID with the original 224-row bound; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"

extern ScanSlot DAT_003e48c4[];

ScanSlot *FUN_0013d6dc(int key, int *out)
{
  ScanSlot *result = 0;
  int i = 0;
  ScanSlot *p = DAT_003e48c4;
  for (;;)
  {
    if (key == p->id)
    {
      result = DAT_003e48c4 + i;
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
