/* HSTMATCH module=EBOOT.BIN start=0x002869cc end=0x00286acc symbol=FUN_002869cc lang=c++ */
/* Reconstruction by an AI agent: port of script_start_002980f8.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
void FUN_00286e08(Obj *);
void FUN_0014c100(StackObj *, void *, int, Obj *);
void FUN_0014c914(Sub *, StackObj *);
void FUN_0014c820(StackObj *, int);
unsigned char FUN_00286af8(Obj *, int);
extern const char DAT_002fe9d0[];
void FUN_00286acc(const char *, ...);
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

extern "C" unsigned char FUN_002869cc(Obj *self, int a1, int a2)
{
    if (self->f4 == 0) {
        return 0;
    }
    if (is_nonempty(self->p8)) {
        FUN_00286e08(self);
    }
    {
        StackObj st;
        FUN_0014c100(&st, self->f4, a1, self);
        FUN_0014c914(self->p8, &st);
        FUN_0014c820(&st, -1);
    }
    unsigned char ok = FUN_00286af8(self, a2);
    if (!ok && self->p8->f4 == 0) {
        FUN_00286acc(DAT_002fe9d0, a1);
    }
    return ok;
}
