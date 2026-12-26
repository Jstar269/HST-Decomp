/* HSTMATCH module=hstp_trans_main.prx start=0x002980f8 end=0x002981f4 symbol=FUN_002980f8 lang=c++ helpers=FUN_00297e90@0x00297e90-0x00297ebc */
/* Reconstruction by an AI agent: port of forward_patrol_0029a5ec.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; helpers=FUN_00297e90@0x00297e90-0x00297ebc (same-file static log stub); names and types await human review. */
struct Node {
    int pad;
    int sub;
};

struct Sub {
    char pad0[4];
    Node *f4;
    char pad1[0xc];
    int *f14;
};

struct Obj {
    char pad0[4];
    void *f4;
    Sub *p8;
};

struct StackObj {
    char data[36];
};

extern "C" {
void FUN_00298504(Obj *);
void FUN_00157ad0(StackObj *, void *, int, Obj *);
void FUN_001583fc(Sub *, StackObj *);
void FUN_00158308(StackObj *, int);
unsigned char FUN_002981f4(Obj *, int);
extern const char DAT_003a78f8[];
static void FUN_00297e90(...) {}
}

static inline int is_nonempty(Sub *s)
{
    Node *n = s->f4;
    int ok = 0;
    if (n != 0) {
        int e = (n != 0) ^ 1;
        int b;
        if (e == 0)
            b = (s->f14 == &n->sub) ^ 1;
        else
            b = e ^ 1;
        if (b)
            ok = 1;
    }
    return ok;
}

extern "C" unsigned char FUN_002980f8(Obj *self, int a1, int a2)
{
    if (self->f4 == 0) {
        return 0;
    }
    if (is_nonempty(self->p8)) {
        FUN_00298504(self);
    }
    {
        StackObj st;
        FUN_00157ad0(&st, self->f4, a1, self);
        FUN_001583fc(self->p8, &st);
        FUN_00158308(&st, -1);
    }
    unsigned char ok = FUN_002981f4(self, a2);
    if (!ok && self->p8->f4 == 0) {
        FUN_00297e90(DAT_003a78f8, a1);
    }
    return ok;
}
