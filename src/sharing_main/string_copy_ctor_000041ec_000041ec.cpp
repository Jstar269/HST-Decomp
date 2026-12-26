/* HSTMATCH module=hstp_trans_main.prx start=0x000041ec end=0x000042cc symbol=FUN_000041ec lang=c++ */
/* Clone of src/eboot/string_copy_ctor_000041ec.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct in_tag_000041ec {};
struct fwd_tag_000041ec : in_tag_000041ec {};
extern "C" int FUN_00003064(const void *o);
extern "C" void FUN_00003828(void *t, int a);
extern "C" int FUN_000030d0(const void *o);
extern "C" void *FUN_00003004(void *t);
extern "C" const void *FUN_000030a8(const void *o);
extern "C" void FUN_00003eb4(void *dst, const void *src);
extern "C" void FUN_00002fc0(void *t);
extern "C" const int *FUN_00003148(const void *o);
extern "C" void FUN_00003ed4(void *t, int n);
extern "C" const char *FUN_00003088(const void *o);
extern "C" void FUN_00003370(void *t, int a, int b, const char *f, const char *l, fwd_tag_000041ec);

extern "C" void *FUN_000041ec(void *t, const void *o)
{
    FUN_00003828(t, FUN_00003064(o));
    if (!FUN_000030d0(o)) {
        FUN_00003eb4(FUN_00003004(t), FUN_000030a8(o));
    } else {
        FUN_00002fc0(t);
        FUN_00003ed4(t, *FUN_00003148(o));
        const char *f = FUN_00003088(o);
        const char *b = FUN_00003088(o);
        FUN_00003370(t, 0, 0, f, b + *FUN_00003148(o), fwd_tag_000041ec());
    }
    return t;
}
