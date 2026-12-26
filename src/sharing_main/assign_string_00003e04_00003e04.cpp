/* HSTMATCH module=hstp_trans_main.prx start=0x00003e04 end=0x00003eb4 symbol=FUN_00003e04 lang=c++ */
/* Clone of src/eboot/assign_string_00003e04.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Str;
struct SmallRep { unsigned words[3]; };
extern "C" {
int FUN_000030d0(const Str *);
SmallRep *FUN_00003004(Str *);
const SmallRep *FUN_000030a8(const Str *);
SmallRep *FUN_00003eb4(SmallRep *, const SmallRep *);
unsigned *FUN_00003190(Str *);
unsigned char FUN_00003168(Str *);
Str *FUN_00003d80(Str *, unsigned, unsigned, const Str *);
}

extern "C" Str *FUN_00003e04(Str *dst, const Str *src)
{
    unsigned char large = FUN_000030d0(dst);
    if (!large && !FUN_000030d0(src)) {
        SmallRep *out = FUN_00003004(dst);
        FUN_00003eb4(out, FUN_000030a8(src));
        return dst;
    }
    unsigned count = large ? *FUN_00003190(dst) : FUN_00003168(dst);
    return FUN_00003d80(dst, 0, count, src);
}
