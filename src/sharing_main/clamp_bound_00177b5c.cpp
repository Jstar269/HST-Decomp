/* HSTMATCH module=hstp_trans_main.prx start=0x00177b5c end=0x00177bcc symbol=FUN_00177b5c lang=c++ */
/* Clone of src/eboot/clamp_bound_0016b998.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/settings_block.h"

extern int DAT_00387a44;   /* lower bound */
extern int DAT_00387a48;   /* upper bound */
extern "C" SettingsBlock *FUN_00177d4c();

/* Returns v limited to [lo, hi]. */
static inline int Clamp(const int &v, const int &lo, const int &hi)
{
  return v < lo ? lo : (hi < v ? hi : v);
}

/* Stores the value clamped to its bounds into the +0x1038 setting. */
extern "C" void FUN_00177b5c(u16 value)
{
  SettingsBlock *settings = FUN_00177d4c();
  settings->unk1038 = (u16)Clamp(value, DAT_00387a44, DAT_00387a48);
}
