/* HSTMATCH module=EBOOT.BIN start=0x00049d34 end=0x00049da4 symbol=FUN_00049d34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the 64-byte records returned by the virtual getter, and by an AI agent (Claude Code, claude-opus-5-6): name the row before its field is read; exact match verified; names and types await human review. */
struct RoundRow {
    char pad00[0x30];
    float unk30;
    char pad34[12];
};

struct Inner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual RoundRow *v4();
};

struct Outer
{
    Inner *inner;
    int pad04;
    int state;
    int pad0c;
    int pad10;
    int index;
    int other;
};

extern "C" int FUN_00049d34(Outer *self)
{
    int n = 0;
    if (self->state >= 0 && self->other >= 0)
    {
        RoundRow *base = self->inner->v4();
        RoundRow *row = &base[self->index];
        n = (int)(0.5f - row->unk30);
    }
    return n;
}
