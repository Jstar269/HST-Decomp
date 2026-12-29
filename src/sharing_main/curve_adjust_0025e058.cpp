/* HSTMATCH module=hstp_trans_main.prx start=0x0025e058 end=0x0025e0c0 symbol=FUN_0025e058 lang=c++ */
/* Clone of src/eboot/curve_adjust_0024de20.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the range is written as an interpolation between 0.1 and 0.9; exact match verified; names and types await human review. */
extern "C" float FUN_0025dfc4(float, int);

static inline float Lerp(float a, float b, float t) { return t * (b - a) + a; }

/* The eased value; between the ends it is kept inside 0.1 .. 0.9. */
extern "C" float FUN_0025e058(float value, int mode)
{
    value = FUN_0025dfc4(value, mode);
    if (!(value <= 0.0f || value >= 1.0f))
        value = Lerp(0.1f, 0.9f, value);
    return value;
}
