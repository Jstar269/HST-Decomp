/* HSTMATCH module=hstp_trans_main.prx start=0x0022d0a4 end=0x0022d130 symbol=FUN_0022d0a4 lang=c99 */
/* Clone of src/eboot/FUN_0021db30_0021db30.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: typed the float zero argument and placed the receiver first in the helper prototype; readability pass; exact match verified; names and types await human review. */
#include "hst/lobby_gauge.h"

extern void FUN_0022d130(LobbyGauge *);
extern void FUN_0022d288(LobbyGauge *);
extern void FUN_0022d4e0(LobbyGauge *, int);
extern void FUN_0022d604(LobbyGauge *, float);
extern void FUN_0022d6c0(LobbyGauge *, int);
extern void FUN_0022d780(LobbyGauge *, float);
extern void FUN_0022d7d0(LobbyGauge *, float, float);
extern void FUN_0022da40(LobbyGauge *, int, int);

/* Resets the gauge: clears the stored state and runs the helper reset calls in order. */
void FUN_0022d0a4(LobbyGauge *self)
{
  self->unk1e8 = -1;
  self->unk1ec = 0;
  FUN_0022d4e0(self,0);
  FUN_0022d604(self,0.0f);
  FUN_0022d780(self,1.0f);
  FUN_0022da40(self,0,0);
  FUN_0022d7d0(self,0.0f,0.0f);
  FUN_0022d6c0(self,0);
  FUN_0022d130(self);
  FUN_0022d288(self);
}
