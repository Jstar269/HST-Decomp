/* HSTMATCH module=hstp_trans_main.prx start=0x001778e4 end=0x00177994 symbol=FUN_001778e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): record entry through the settings block's bounds-checked accessor; exact match verified; names and types await human review. */
/* Clamps `value` to the limits and stores it as the halfword of settings entry `idx`. */
#include "hst/settings_block.h"

extern int DAT_00387a34;
extern int DAT_00387a38;

extern "C" SettingsBlock *FUN_00177d4c(int a, int b);

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_001778e4(int idx, int value)
{
    SettingsBlock *settings = FUN_00177d4c(idx, value);
    unsigned short clamped = Clamp((unsigned short)value, DAT_00387a34, DAT_00387a38);
    settings->Entry(idx)->unk2 = clamped;
}
