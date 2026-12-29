/* HSTMATCH module=hstp_trans_main.prx start=0x002a28c8 end=0x002a28d4 symbol=FUN_002a28c8 lang=c99 */
/* Clone of src/eboot/FUN_002911c0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the unsigned status byte; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u8 FUN_002a28c8(ScreenStatus **self)
{
  return (*self)->unk29;
}
