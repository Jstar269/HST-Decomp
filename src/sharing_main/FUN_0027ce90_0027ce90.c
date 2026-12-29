/* HSTMATCH module=hstp_trans_main.prx start=0x0027ce90 end=0x0027cef0 symbol=FUN_0027ce90 lang=c99 */
/* Clone of src/eboot/FUN_0026beb8_0026beb8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: restored the second initialization-helper argument; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/sharing_screen.h"

extern u32 DAT_003751d4;
extern void FUN_0001dc34();
extern void FUN_0001de88();
extern void FUN_0027cef0(SharingScreen *self, int param_2);
extern void FUN_002924a0();

/* Re-initialises the sharing screen: sets its two flag bytes, runs the helper and passes the first word on. */
void FUN_0027ce90(SharingScreen *self)
{
  FUN_0001dc34(DAT_003751d4,0x2000);
  FUN_0001de88(DAT_003751d4,0x2000,1);
  self->unkbbc = 1;
  self->unkbc4 = 0;
  FUN_0027cef0(self,1);
  FUN_002924a0(self->unk0);
}
