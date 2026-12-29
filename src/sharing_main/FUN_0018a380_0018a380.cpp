/* HSTMATCH module=hstp_trans_main.prx start=0x0018a380 end=0x0018a3f0 symbol=FUN_0018a380 lang=c++ */
/* Clone of src/eboot/FUN_0017dc8c_0017dc8c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a/v2) corrected by an AI agent: this/float argument order and clamp access; readability pass; exact match verified; names and types await human review. */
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

/* Set the manager's value and clamp it to the settings' limits. */
extern "C" void FUN_0018a380(SlotMgr *self,float value)
{
  SlotSettings *settings;
  
  settings = FUN_00177ea4();
  self->value = value;
  self->value = Clamp(Current(self), settings->lo, settings->hi);
  return;
}
