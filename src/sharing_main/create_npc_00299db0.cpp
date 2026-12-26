/* HSTMATCH module=hstp_trans_main.prx start=0x00299db0 end=0x00299f90 symbol=FUN_00299db0 lang=c++ helpers=FUN_00297e90@0x00297e90-0x00297ebc */
/* Reconstruction by an AI agent: port of create_npc_from_pc_00299f90.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" char DAT_002d20e8[], DAT_002d20d0[], DAT_002d20b8[];

struct Game { char pad[0x3c]; int unk3c; char pad40[12]; int *npc; unsigned count; char pad54[0x78]; int unkcc; };
extern "C" Game *DAT_003f344c;
extern "C" char DAT_003a7970[];
extern "C" char DAT_003a7944[];
extern "C" char DAT_003a798c[];
extern "C" char DAT_003a78f0[];
extern "C" char DAT_003a79bc[];
extern "C" struct Npc *FUN_00000bcc(unsigned);
extern "C" Npc *FUN_00131b48(Npc *);
extern "C" void FUN_001d4d00(int, int, void *);
extern "C" void FUN_000143b0(void *, char *, int, int);
extern "C" void FUN_001579f8(int, int);
extern "C" int FUN_0016243c(int, void *);
extern "C" int FUN_00014a40(void *);
extern "C" int FUN_00000a90(unsigned);
extern "C" void FUN_000149a8(int, void *);
extern "C" int FUN_00157c78(int, char *);
extern "C" void FUN_000962f4(Npc *, int);
extern "C" void FUN_002980f8(void *, char *, int);

extern "C" {
static void FUN_00297e90(...) { }
}

struct SubBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void start(int, int, int, int);
};

struct Sub : SubBase {
    int unke4;
    char pade8[8];
    int unkf0;
};
struct Npc {
    char pad[0xe0];
    Sub sub;
    char padf4[0x1c];
    int unk110, unk114, unk118, unk11c;
};
extern "C" void FUN_00299db0(int index, int kind, int variant)
{
    char buf[256];
    Npc *p;
    int q;

    if ((unsigned)index >= DAT_003f344c->count) {
        FUN_00297e90(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94);
        for (;;) {}
    }
    if (DAT_003f344c->npc[index] != 0) {
        FUN_00297e90(DAT_003a7944, index, kind, variant);
        return;
    }
    {
        FUN_00297e90(DAT_003a7970, index, kind, variant);
        p = FUN_00000bcc(0x420);
        if (p != 0)
            p = FUN_00131b48(p);
        p->unk110 = index;
        p->unk114 = kind;
        p->unk118 = variant;
        p->sub.start(1, kind, variant, 0);
        void *part = p;
        if (p)
            part = &p->sub;
        FUN_001d4d00((int)DAT_003f344c, index, part);
        FUN_000143b0(buf, DAT_003a798c, DAT_003f344c->unkcc + 1, index);
        if (p->sub.unke4 != 0) {
            FUN_001579f8(p->sub.unke4, 1);
            p->sub.unke4 = 0;
        }
        p->sub.unke4 = FUN_0016243c(DAT_003f344c->unk3c, buf);
        q = FUN_00014a40(buf);
        p->sub.unkf0 = FUN_00000a90(q + 1);
        FUN_000149a8(p->sub.unkf0, buf);
        if (p->sub.unke4 != 0)
            p->unk11c = FUN_00157c78(p->sub.unke4, DAT_003a78f0);
        FUN_000962f4(p, 5);
        FUN_002980f8(&p->sub, DAT_003a79bc, 0);
    }
}
