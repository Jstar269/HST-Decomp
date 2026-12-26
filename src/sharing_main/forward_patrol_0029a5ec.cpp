/* HSTMATCH module=hstp_trans_main.prx start=0x0029a5ec end=0x0029a6c8 symbol=FUN_0029a5ec lang=c++ */
/* Clone of src/eboot/forward_patrol_00288e50.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
    char pad1[4];
    Sub *p12;
    char pad2[0x20];
    int f30;
    int f34;
    int f38;
    int f3c;
};

struct StackObj {
    char data[36];
};

extern "C" void FUN_00157be4(StackObj *, void *, int, Obj *);
extern "C" void FUN_001583fc(Sub *, StackObj *);
extern "C" void FUN_00158308(StackObj *, int);
extern "C" int FUN_00158920(Sub *, int);
extern "C" void FUN_00297e90(...);
extern char DAT_003a7a58[];

static inline int is_nonempty(Sub *s) {
    Node *n = s->f4;
    int ok = 0;
    if (n != 0) {
        int e = (n != 0) ^ 1;
        int b;
        if (e == 0) b = (s->f14 == &n->sub) ^ 1; else b = e ^ 1;
        if (b) ok = 1;
    }
    return ok;
}

extern "C" void FUN_0029a5ec(Obj *o, int n)
{
    if (n > 0) {
        if (!is_nonempty(o->p12)) {
            if (o->f4 != 0) {
                StackObj st;
                FUN_00157be4(&st, o->f4, o->f3c, o);
                FUN_001583fc(o->p12, &st);
                FUN_00158308(&st, -1);
            }
        }
        if (FUN_00158920(o->p12, n) == 0) {
            FUN_00297e90(DAT_003a7a58, o->f30, o->f34, o->f38, n);
        }
    }
}
