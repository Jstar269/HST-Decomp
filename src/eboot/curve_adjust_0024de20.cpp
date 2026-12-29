/* HSTMATCH module=EBOOT.BIN start=0x0024de20 end=0x0024de88 symbol=FUN_0024de20 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the range is written as an interpolation between 0.1 and 0.9; exact match verified; names and types await human review. */
extern "C" float FUN_0024dd8c(float, int);

static inline float Lerp(float a, float b, float t) { return t * (b - a) + a; }

/* The eased value; between the ends it is kept inside 0.1 .. 0.9. */
extern "C" float FUN_0024de20(float value, int mode)
{
    value = FUN_0024dd8c(value, mode);
    if (!(value <= 0.0f || value >= 1.0f))
        value = Lerp(0.1f, 0.9f, value);
    return value;
}
