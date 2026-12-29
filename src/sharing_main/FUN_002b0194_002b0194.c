/* HSTMATCH module=hstp_trans_main.prx start=0x002b0194 end=0x002b0200 symbol=FUN_002b0194 lang=c99 */
/* Clone of src/eboot/FUN_002a0d88_002a0d88.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: the update test is one bool expression, taken before the two stores; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct PairHolder {
  char pad[0x108];
  float a;            /* 0x108 */
  float b;            /* 0x10c */
} PairHolder;

extern void FUN_00113a50();

/* Stores a pair of floats and calls FUN_00113a50 when either value changed (or when forced). */
void FUN_002b0194(float a,float b,PairHolder *self,int force)
{
  bool changed = force != 0 || self->a != a || self->b != b;

  self->a = a;
  self->b = b;
  if (changed) {
    FUN_00113a50();
  }
}
