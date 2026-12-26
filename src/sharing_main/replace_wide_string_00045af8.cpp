/* HSTMATCH module=hstp_trans_main.prx start=0x00045af8 end=0x00045b90 symbol=FUN_00045af8 lang=c++ */
/* Clone of src/eboot/replace_wide_string_000459f8.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma exceptions off
struct Str {
    union {
        unsigned flags;
        struct { unsigned char longForm:1, length:7; } small;
    };
    unsigned size;
};
struct input_tag {};
struct fwd_tag : input_tag {};
extern "C" int FUN_00045b90(const unsigned short *);
extern "C" void FUN_00045bf4(Str *, unsigned, unsigned, const unsigned short *, const unsigned short *, fwd_tag);
static void replace(Str *, unsigned, unsigned, const unsigned short *);

extern "C" void FUN_00045af8(Str *s, const unsigned short *text)
{
    unsigned length = s->flags & 1 ? s->size : s->small.length;
    replace(s, 0, length, text);
}

static void replace(Str *s, unsigned pos, unsigned n, const unsigned short *text)
{
    FUN_00045bf4(s, pos, n, text, text + FUN_00045b90(text), fwd_tag());
}
