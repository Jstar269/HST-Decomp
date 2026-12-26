/* HSTMATCH module=hstp_trans_main.prx start=0x00248f48 end=0x002491a0 symbol=FUN_00248f48 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
struct Vec_00248f48 { char pad[16]; };
struct Part_00248f48 {
    void *vtbl;
    char pad_04[12];
    Vec_00248f48 a;
    Vec_00248f48 b;
    inline void Init();
};
struct Menu_00248f48 {
    void *vtbl;
    char pad_0004[0x3c - 4];
    int f3c;
    int f40;
    int f44;
    int f48;
    unsigned char done;
    char pad_004d[0x50 - 0x4d];
    char list[0x17a4 - 0x50];
    int f17a4;
    int f17a8;
    int f17ac;
    int f17b0;
    int f17b4;
    int f17b8;
    int f17bc;
    int f17c0;
    int f17c4;
    int f17c8;
    int f17cc;
    int f17d0;
    int f17d4;
    int f17d8;
    int f17dc;
    int f17e0;
    int f17e4;
    int f17e8;
    int f17ec;
    int f17f0;
    int f17f4;
    int f17f8;
    int f17fc;
    int f1800;
    int f1804;
    int f1808;
    int f180c;
    int f1810;
    int f1814;
    int f1818;
    int f181c;
    int f1820;
    int f1824;
    int f1828;
    int f182c;
    int f1830;
    int f1834;
    int f1838;
    int f183c;
    int f1840;
    int f1844;
    int f1848;
    int f184c;
    int f1850;
    int f1854;
    Part_00248f48 part0;
    Part_00248f48 part1;
    int f18b8;
    int f18bc;
    int f18c0;
    int f18c4;
    int f18c8;
    int f18cc;
    int f18d0;
    Part_00248f48 part2;
    Part_00248f48 part3;
    unsigned char mode;
};
extern "C" char DAT_003b2b7c[], DAT_003b0388[], DAT_003b9120[];
extern "C" Menu_00248f48 *DAT_003f39ec;
extern "C" int DAT_003f39a8;
extern "C" void *DAT_003e1a08;
extern "C" void *DAT_003f344c;
extern "C" void FUN_0001ec44(void *);
extern "C" void FUN_0001ef34(void *, void *);
extern "C" void FUN_0024b950(void *);
extern "C" void FUN_00065884(void *);
extern "C" void FUN_0008d97c(void *);
extern "C" int FUN_002bf370(int);
extern "C" void FUN_002bf498(void *, void *, int);
extern "C" void FUN_00065884(void *);
extern "C" void FUN_0008d97c(void *);
inline void Part_00248f48::Init()
{
    FUN_00065884(this);
    vtbl = DAT_003b0388;
    FUN_0008d97c(&a);
    FUN_0008d97c(&b);
}
extern "C" Menu_00248f48 *FUN_00248f48(Menu_00248f48 *self, int mode)
{
    FUN_0001ec44(self);
    self->vtbl = DAT_003b2b7c;
    FUN_0024b950(self->list);
    self->f1818 = 0;
    self->f181c = 0;
    self->f1820 = 0;
    self->f182c = 0;
    self->f1830 = 0;
    self->f1834 = 0;
    self->f1838 = 0;
    self->f183c = 0;
    self->f1840 = 0;
    self->f1844 = 0;
    self->f1848 = 0;
    self->f184c = 0;
    {
        Part_00248f48 *p = &self->part0;
        FUN_00065884(p);
        p->vtbl = DAT_003b0388;
        FUN_0008d97c(&p->a);
        FUN_0008d97c(&p->b);
    }
    {
        Part_00248f48 *p = &self->part1;
        FUN_00065884(p);
        p->vtbl = DAT_003b0388;
        FUN_0008d97c(&p->a);
        FUN_0008d97c(&p->b);
    }
    self->f18b8 = 0;
    self->f18bc = 0;
    self->f18c0 = 0;
    self->f18c4 = 0;
    self->f18c8 = 0;
    self->f18cc = 0;
    self->f18d0 = 0;
    {
        Part_00248f48 *p = &self->part2;
        FUN_00065884(p);
        p->vtbl = DAT_003b0388;
        FUN_0008d97c(&p->a);
        FUN_0008d97c(&p->b);
    }
    {
        Part_00248f48 *p = &self->part3;
        FUN_00065884(p);
        p->vtbl = DAT_003b0388;
        FUN_0008d97c(&p->a);
        FUN_0008d97c(&p->b);
    }
    DAT_003f39ec = self;
    self->f3c = 0;
    self->f48 = 0;
    self->f40 = 1;
    self->f44 = 0;
    self->f17a4 = 0;
    self->f17a8 = 0;
    self->f17ac = 0;
    self->f17b0 = 0;
    self->f17b4 = 0;
    self->f17b8 = 0;
    self->f17bc = 0;
    self->f17c0 = 0;
    self->f17c4 = 0;
    self->f17c8 = 0;
    self->f17cc = 0;
    self->f17d0 = self->f17e0 = 0;
    self->f17d4 = self->f17e4 = 0;
    self->f17d8 = self->f17e8 = 0;
    self->f17dc = self->f17ec = 0;
    self->f17f0 = 0;
    self->f1850 = 0;
    self->f1854 = 0;
    self->mode = mode;
    self->f17f4 = 0;
    self->f17f8 = 0;
    self->f17fc = 0;
    self->f1800 = 0;
    self->f1804 = 0;
    self->f1808 = 0;
    self->f180c = 0;
    self->f1810 = 0;
    self->f1814 = 0;
    FUN_002bf498(&self->f1824, &self->f1828, FUN_002bf370(0));
    self->done = 0;
    if (DAT_003f39a8 != 35)
        self->done = 1;
    if (DAT_003e1a08)
        FUN_0001ef34(DAT_003e1a08, self);
    else if (DAT_003f344c)
        FUN_0001ef34(DAT_003f344c, self);
    else
        FUN_0001ef34(DAT_003b9120, self);
    return self;
}
