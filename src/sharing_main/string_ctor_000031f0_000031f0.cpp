/* HSTMATCH module=hstp_trans_main.prx start=0x000031f0 end=0x00003268 symbol=FUN_000031f0 lang=c++ */
/* Clone of src/eboot/string_ctor_000031f0.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of copy_ctor2_0006ce70.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct in_tag_000031f0 {};
struct fwd_tag_000031f0 : in_tag_000031f0 {};
extern "C" void FUN_0000300c(void *t);
extern "C" void FUN_00002fc0(void *t);
extern "C" int FUN_000041d0(const char *s);
extern "C" void FUN_00003ed4(void *t, int n);
extern "C" void FUN_00003370(void *t, int a, int b, const char *f, const char *l, fwd_tag_000031f0);
extern "C" void *FUN_000031f0(void *t, const char *s)
{
    FUN_0000300c(t);
    FUN_00002fc0(t);
    int n = FUN_000041d0(s);
    FUN_00003ed4(t, n);
    FUN_00003370(t, 0, 0, s, s + n, fwd_tag_000031f0());
    return t;
}
