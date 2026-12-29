/* HSTMATCH module=hstp_trans_main.prx start=0x0024a9e0 end=0x0024aa98 symbol=FUN_0024a9e0 lang=c99 */
/* Clone of src/eboot/FUN_0023a848_0023a848.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0) corrected by an AI agent: wrote the threshold as count >= 2 to match the retail comparison result register; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/hist_obj.h"

/* Config byte holding two signed 2-bit fields in its low nibble. */
typedef struct ConfigByte {
  char pad00[0x89];
  signed char bits;  /* 0x89 */
} ConfigByte;

extern ConfigByte * DAT_003751d4;
extern void FUN_00249790();
extern void FUN_00249c14();
extern void FUN_0024c444();

/* Runs the helpers, then shifts both histories one entry older and records the two 2-bit fields of the config byte as the newest entries. */
void FUN_0024a9e0(HistObj *self)
{
  FUN_00249790();
  if (self->unk3c >= 2) {
    FUN_00249c14(self);
  }
  FUN_0024c444(self->unk50);
  self->histA[4] = self->histA[3];
  self->histB[4] = self->histB[3];
  self->histA[3] = self->histA[2];
  self->histB[3] = self->histB[2];
  self->histA[2] = self->histA[1];
  self->histB[2] = self->histB[1];
  self->histA[1] = self->histA[0];
  self->histB[1] = self->histB[0];
  self->histA[0] = ((int)DAT_003751d4->bits << 0x1e) >> 0x1e;
  self->histB[0] = ((int)DAT_003751d4->bits << 0x1a) >> 0x1e;
}
