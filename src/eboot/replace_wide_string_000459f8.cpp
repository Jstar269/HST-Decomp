/* HSTMATCH module=EBOOT.BIN start=0x000459f8 end=0x00045a90 symbol=FUN_000459f8 lang=c++ */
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
extern "C" int FUN_00045a90(const unsigned short *);
extern "C" void FUN_00045af4(Str *, unsigned, unsigned, const unsigned short *, const unsigned short *, fwd_tag);
static void replace(Str *, unsigned, unsigned, const unsigned short *);

extern "C" void FUN_000459f8(Str *s, const unsigned short *text)
{
    unsigned length = s->flags & 1 ? s->size : s->small.length;
    replace(s, 0, length, text);
}

static void replace(Str *s, unsigned pos, unsigned n, const unsigned short *text)
{
    FUN_00045af4(s, pos, n, text, text + FUN_00045a90(text), fwd_tag());
}
