/* HSTMATCH module=hstp_trans_main.prx start=0x001a6b24 end=0x001a6b98 symbol=FUN_001a6b24 lang=c99 */
/* Clone of src/eboot/gcall_clamp_0019a19c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a2/v0) corrected by an AI agent: byte field at +0xea read as unsigned char (lbu) instead of char; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003eaad8;
extern float FUN_000f3560(float value,float limit,float rate,float step);
extern void FUN_00108a2c();
extern void FUN_001a6900();
extern int FUN_001bfc3c();

typedef struct Source {
  char pad00[0xea];
  u8 flag;  /* 0xea */
} Source;

typedef struct Ramp {
  char pad00[0x54];
  Source *source;  /* 0x54 */
  char pad58[4];
  float value;     /* 0x5c */
} Ramp;

/* Call the shared helper when the source flag is set, then ease value toward its limit and refresh. */
void FUN_001a6b24(Ramp *self)
{
  float next;
  
  if (self->source->flag != 0) {
    FUN_001bfc3c((int *)&DAT_003eaad8,1);
  }
  next = FUN_000f3560(self->value,1.0f,0.5f,0.005f);
  self->value = next;
  FUN_001a6900(self);
  FUN_00108a2c(self);
}
