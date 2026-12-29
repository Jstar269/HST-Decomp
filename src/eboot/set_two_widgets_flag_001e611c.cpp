/* HSTMATCH module=EBOOT.BIN start=0x001e611c end=0x001e617c symbol=FUN_001e611c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): documented how both widget holders receive the inverse of the enable setting; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the addresses of the two holders are taken into locals in front of the test; written directly or through an inline, each branch computes its own. */
extern "C" void FUN_000ffb3c(void *p, int v);
struct Holder {
    void *w;
    int pad[4];
    void Set(int v) { FUN_000ffb3c(w, v); }
};
struct Obj {
    char pad0[0x1a84];
    Holder h0;
    Holder h1;
};
extern "C" void FUN_001e611c(Obj *o, int enable)
{
    Holder *a = &o->h0;
    Holder *b = &o->h1;
    if (enable != 0) {
        a->Set(0);
        b->Set(0);
    } else {
        a->Set(1);
        b->Set(1);
    }
}
