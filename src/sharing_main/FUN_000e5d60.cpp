/* HSTMATCH module=hstp_trans_main.prx start=0x000e5d60 end=0x000e5e64 symbol=FUN_000e5d60 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/FUN_000e1798.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the members from 0x5c to the end are cleared by a small inline Clear(p, size) whose size is end minus start; the absolute value by an inline Abs(); exact match verified; names and types await human review. */
struct Ref {
    char pad00[0x18];
    short unk18;
    char pad1a[0x30 - 0x1a];
    int unk30;
};

struct Scene {
    virtual void unkVirtual0();
    virtual void unkVirtual1();
    virtual void unkVirtual2();
    virtual void unkVirtual3();
    virtual void unkVirtual4();
    virtual void unkVirtual5(int);
    char pad04[0x3c - 4];
    Ref *ref;           /* 0x3c */
    char pad40[0x5c - 0x40];
    int unk5c;          /* 0x5c first of the members that are cleared together */
    bool unk60;
    bool unk61;
    char pad62[0x74 - 0x62];
    float unk74;
    char pad78[0x90 - 0x78];
    int unk90;
    char pad94[0xc0 - 0x94];
};

static inline void Clear(void *start, int size)
{
    char *p = (char *)start;

    for (int i = 0; i < size; i++)
        *p++ = 0;
}

static inline int Abs(int value)
{
    return value < 0 ? -value : value;
}

/* Clears everything from unk5c to the end of the object and starts from the values of `ref`. */
extern "C" void FUN_000e5d60(Scene *self)
{
    Clear(&self->unk5c, (int)sizeof(Scene) - ((char *)&self->unk5c - (char *)self));
    self->unk60 = true;
    self->unkVirtual5(self->ref->unk30);
    self->unk61 = true;
    self->unk90 = Abs(self->ref->unk18);
    self->unk74 = 1.0f;
}
