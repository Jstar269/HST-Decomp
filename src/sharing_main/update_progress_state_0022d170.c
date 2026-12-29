/* HSTMATCH module=hstp_trans_main.prx start=0x0022d170 end=0x0022d1f8 symbol=FUN_0022d170 lang=c99 */
/* Clone of src/eboot/update_progress_state_0021dbfc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The value is stored first; the percentage is computed from the stored value. */
#include "hst/lobby_gauge.h"

#define PERCENT_FULL 100.0f

extern void FUN_0022d4e0(LobbyGauge *self,int page);
extern void FUN_0022d604(LobbyGauge *self,float percent);
extern int FUN_002bf370(int handle);

/* Refreshes the gauge: reads the progress value, converts it to a percentage of rangeMin..rangeMax, then updates
   the page and the bar. */
void FUN_0022d170(LobbyGauge *self)
{
  float percent;
  self->unk1fc = FUN_002bf370(self->unk170);
  self->value = self->source;
  percent = (float)(self->value - self->rangeMin) * PERCENT_FULL /
             (float)(self->rangeMax - self->rangeMin);
  FUN_0022d4e0(self,self->unk1cc - 1);
  FUN_0022d604(self,percent);
}
