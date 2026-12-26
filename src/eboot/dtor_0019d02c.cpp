/* HSTMATCH module=EBOOT.BIN start=0x0019d02c end=0x0019d1a4 symbol=FUN_0019d02c lang=c++ */
/* Reconstruction by an AI agent: port of dtor_001aa568.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Base {
    const void *vtable;
    char pad4[0x50];
};

struct Name {
    unsigned flags;
    int f4;
    char *p8;
};

struct Member {
    char pad0[0xc];
    Name name;
};

struct Element {
    const void *vtable;
    char pad4[0x44];
};

struct VC_0 {
    virtual ~VC_0();
};

struct Owner : Base {
    Element *items;
    char pad58[0x68 - 0x58];
    Member m68;
    char pad80[0x8c - 0x80];
    VC_0 *obj;
    char pad90[0xa0 - 0x90];
    Base sub;
};

extern "C" {
extern const char DAT_00309230[], DAT_0030926c[];
void FUN_000006e8(Element *, void (*)(Element *, int));
void FUN_000510c0(Element *, int);
void FUN_00102ea4(Base *, int);
void FUN_000462a0(Name *, int);
void FUN_00004138(Member *, int);
void FUN_00000a00(void *);
extern VC_0 *DAT_0034a81c;
extern void *DAT_0034a818;
int FUN_002911c0(void *);
void FUN_002911cc(void *);
void FUN_00291340();
extern char DAT_0034179c[];
void FUN_001b3e2c(char *);
void FUN_001b338c(char *, int);
void FUN_001b2c70(char *);
}

static inline void DestroySub(Base *sub)
{
    if (sub) {
        sub->vtable = DAT_0030926c;
        FUN_00102ea4(sub, 0);
    }
}

static inline void DestroyMember(Member *member)
{
    if (member) {
        FUN_000462a0(&member->name, -1);
        FUN_00004138(member, 0);
    }
}

extern "C" Owner *FUN_0019d02c(Owner *self, short flags)
{
    if (self) {
        self->vtable = DAT_00309230;
        if (DAT_0034a81c && FUN_002911c0(DAT_0034a818))
            FUN_002911cc(DAT_0034a818);
        if (DAT_0034a81c) {
            delete DAT_0034a81c;
            DAT_0034a81c = 0;
        }
        FUN_00291340();
        FUN_001b3e2c(DAT_0034179c);
        FUN_001b338c(DAT_0034179c, 13);
        FUN_001b2c70(DAT_0034179c);
        if (self->obj) {
            delete self->obj;
            self->obj = 0;
        }
        if (self->items) {
            FUN_000006e8(self->items, FUN_000510c0);
            self->items = 0;
        }
        DestroySub(&self->sub);
        DestroyMember(&self->m68);
        FUN_00102ea4(self, 0);
        if (flags > 0)
            FUN_00000a00(self);
    }
    return self;
}
