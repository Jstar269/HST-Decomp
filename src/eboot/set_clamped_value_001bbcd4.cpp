/* HSTMATCH module=EBOOT.BIN start=0x001bbcd4 end=0x001bbd30 symbol=FUN_001bbcd4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): only the note changed; exact match verified; names and types await human review. */
/* Store value clamped to [(float)DAT_002e9d48, DAT_002e9d4c] into the float at +4, then tail-call FUN_001bbab8(obj).
   The lower bound is an int global, converted for the compare and for the result. Exceptions are off as in the other
   sources that end in a call: only then is it a plain jump. */
#pragma exceptions off
extern int DAT_002e9d48;
extern float DAT_002e9d4c;
/* Object with a float parameter at 0x4. */
struct Param {
    char pad0[4];
    float value;    /* 0x4 */
};

extern "C" void FUN_001bbab8(Param *);

static inline float Clamp(float value, const int &lo, const float &hi)
{
    return value < lo ? lo : (!(value > hi) ? value : hi);
}

extern "C" void FUN_001bbcd4(float value, Param *obj)
{
    obj->value = Clamp(value, DAT_002e9d48, DAT_002e9d4c);
    FUN_001bbab8(obj);
}
