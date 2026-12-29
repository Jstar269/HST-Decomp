/* HSTMATCH module=hstp_trans_main.prx start=0x00177ad0 end=0x00177b5c symbol=FUN_00177ad0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): record entry through the settings record's bounds-checked accessor; exact match verified; names and types await human review. */
/* Clamps `val` to the limits and stores it as the byte at 0x01 of settings entry `idx`. */
#include "hst/settings_block.h"

extern int DAT_00387a5c;
extern int DAT_00387a60;
extern SettingsRecord DAT_003eb004;

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_00177ad0(unsigned short idx, unsigned short val)
{
    SettingsRecord *record = &DAT_003eb004;
    unsigned short level = Clamp(val, DAT_00387a5c, DAT_00387a60);
    record->Entry(idx)->unk1 = level;
}
