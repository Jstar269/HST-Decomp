/* HSTMATCH module=hstp_trans_main.prx start=0x001c9abc end=0x001c9b18 symbol=FUN_001c9abc lang=c++ */
/* Clone of src/eboot/set_clamped_value_001bbcd4.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): only the note changed; exact match verified; names and types await human review. */
/* Store value clamped to [(float)DAT_00391980, DAT_00391984] into the float at +4, then tail-call FUN_001c98a0(obj).
   The lower bound is an int global, converted for the compare and for the result. Exceptions are off as in the other
   sources that end in a call: only then is it a plain jump. */
#pragma exceptions off
extern int DAT_00391980;
extern float DAT_00391984;
/* Object with a float parameter at 0x4. */
struct Param {
    char pad0[4];
    float value;    /* 0x4 */
};

extern "C" void FUN_001c98a0(Param *);

static inline float Clamp(float value, const int &lo, const float &hi)
{
    return value < lo ? lo : (!(value > hi) ? value : hi);
}

extern "C" void FUN_001c9abc(float value, Param *obj)
{
    obj->value = Clamp(value, DAT_00391980, DAT_00391984);
    FUN_001c98a0(obj);
}
