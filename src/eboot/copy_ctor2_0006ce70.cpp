/* HSTMATCH module=EBOOT.BIN start=0x0006ce70 end=0x0006cedc symbol=FUN_0006ce70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): describe initializing the destination and copying a forward iterator range; exact match verified; names and types await human review. */
struct in_tag_0006ce70 {};
struct fwd_tag_0006ce70 : in_tag_0006ce70 {};
extern "C" int FUN_0006cf14(void *o);
extern "C" void FUN_0006cf00(void *t, int a);
extern "C" void *FUN_0006cef8(void *o);
extern "C" void *FUN_0006cedc(void *o);
extern "C" void FUN_0006af20(void *t, void *f, void *l, fwd_tag_0006ce70);
extern "C" void *FUN_0006ce70(void *t, void *o)
{
    FUN_0006cf00(t, FUN_0006cf14(o));
    FUN_0006af20(t, FUN_0006cef8(o), FUN_0006cedc(o), fwd_tag_0006ce70());
    return t;
}
