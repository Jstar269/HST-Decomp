/* HSTMATCH module=EBOOT.BIN start=0x0016b720 end=0x0016b7d0 symbol=FUN_0016b720 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): record entry through the settings block's bounds-checked accessor; exact match verified; names and types await human review. */
/* Clamps `value` to the limits and stores it as the halfword of settings entry `idx`. */
#include "hst/settings_block.h"

extern int DAT_002e0478;
extern int DAT_002e047c;

extern "C" SettingsBlock *FUN_0016bb88(int a, int b);

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_0016b720(int idx, int value)
{
    SettingsBlock *settings = FUN_0016bb88(idx, value);
    unsigned short clamped = Clamp((unsigned short)value, DAT_002e0478, DAT_002e047c);
    settings->Entry(idx)->unk2 = clamped;
}
