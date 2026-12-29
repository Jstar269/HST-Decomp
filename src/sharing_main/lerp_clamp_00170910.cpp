/* HSTMATCH module=hstp_trans_main.prx start=0x00170910 end=0x001709a0 symbol=FUN_00170910 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): describe the bounded interpolation over nine steps; exact match verified; names and types await human review. */
extern "C" float FUN_001706b0(void);
extern "C" float DAT_0038793c, DAT_00387940, DAT_003ea5d8, DAT_003ea5d4;
static inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (!(v > hi) ? v : hi); }
extern "C" float FUN_00170910(void)
{
    float t = FUN_001706b0();
    float x = Clamp(t, DAT_0038793c, DAT_00387940);
    return DAT_003ea5d8 + (x / 9.0f) * (DAT_003ea5d4 - DAT_003ea5d8);
}
