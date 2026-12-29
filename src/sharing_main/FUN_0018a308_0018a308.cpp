/* HSTMATCH module=hstp_trans_main.prx start=0x0018a308 end=0x0018a380 symbol=FUN_0018a308 lang=c++ */
/* Clone of src/eboot/FUN_0017dc14_0017dc14.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: this/float argument order and clamp access; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_mgr.h"

extern "C" SlotSettings *FUN_00177ea4();

static inline float Clamp(const float &value, const float &low, const float &high)
{
  return value < low ? low : (!(value > high) ? value : high);
}

static inline const float &Current(const SlotMgr *state)
{
  return state->value;
}

/* Add `delta` to the manager's value and clamp it to the settings' limits. */
extern "C" void FUN_0018a308(SlotMgr *self,float delta)
{
  SlotSettings *settings;
  
  settings = FUN_00177ea4();
  self->value = self->value + delta;
  self->value = Clamp(Current(self), settings->lo, settings->hi);
}
