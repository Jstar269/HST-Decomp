/* HSTMATCH module=EBOOT.BIN start=0x0016b90c end=0x0016b998 symbol=FUN_0016b90c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): record entry through the settings record's bounds-checked accessor; exact match verified; names and types await human review. */
/* Clamps `val` to the limits and stores it as the byte at 0x01 of settings entry `idx`. */
#include "hst/settings_block.h"

extern int DAT_002e04a0;
extern int DAT_002e04a4;
extern SettingsRecord DAT_00341ccc;

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_0016b90c(unsigned short idx, unsigned short val)
{
    SettingsRecord *record = &DAT_00341ccc;
    unsigned short level = Clamp(val, DAT_002e04a0, DAT_002e04a4);
    record->Entry(idx)->unk1 = level;
}
