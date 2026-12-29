/* HSTMATCH module=hstp_trans_main.prx start=0x000460fc end=0x00046148 symbol=FUN_000460fc lang=c++ */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): append a one-character range with the forward iterator tag used by wide string replacement; exact match verified; names and types await human review. */
struct Str {
    union {
        unsigned flags;
        struct { unsigned char longForm : 1, length : 7; } small;
    };
    unsigned size;
    unsigned short *data;
};
struct input_tag {};
struct fwd_tag : input_tag {};

extern "C" Str *FUN_00045bf4(Str *, unsigned, unsigned, const unsigned short *, const unsigned short *, fwd_tag);

extern "C" void FUN_000460fc(Str *s, unsigned short c)
{
    unsigned n;
    if ((s->flags & 1) != 0)
        n = s->size;
    else
        n = s->small.length;
    FUN_00045bf4(s, n, 0, &c, &c + 1, fwd_tag());
}
