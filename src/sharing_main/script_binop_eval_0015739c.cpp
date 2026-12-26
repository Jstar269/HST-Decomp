/* HSTMATCH module=hstp_trans_main.prx start=0x0015739c end=0x001578ac symbol=FUN_0015739c rodata=0x002d1cf8 lang=c++ */
/* Reconstruction by an AI agent: port of script_binop_eval_0014ba88.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" {
extern const char DAT_003834cc[], DAT_00383520[], DAT_00383534[], DAT_00383548[], DAT_0038350c[];
extern char DAT_003b172c[];
extern char DAT_003b16bc[];
void *FUN_00000bcc(unsigned);
void FUN_00157280(const char *, ...);
}

struct Expr {
    virtual void v0();
    virtual int IsOperator();
    virtual int IsFloat();
    virtual int GetInt(int ctx);
    virtual float GetFloat(int ctx);
};
struct Op : Expr {
    int kind;
};
union Num {
    float f;
    int i;
};
struct Result {
    void *vt;
    int type;
    float val;
};

extern "C" void FUN_0015739c(Expr *a, Op *op, Expr *b, int ctx)
{
    if (!(!a->IsOperator())) {
        FUN_00157280(DAT_003834cc, DAT_00383520, DAT_0038350c, 126);
        for (;;) {}
    }
    if (!(!b->IsOperator())) {
        FUN_00157280(DAT_003834cc, DAT_00383534, DAT_0038350c, 127);
        for (;;) {}
    }
    if (!(op->IsOperator())) {
        FUN_00157280(DAT_003834cc, DAT_00383548, DAT_0038350c, 128);
        for (;;) {}
    }
    int type = 1;
    Num r;
    if (a->IsFloat() || b->IsFloat()) {
        Num va;
        if (a->IsFloat())
            va.f = a->GetFloat(ctx);
        else
            va.f = (float)a->GetInt(ctx);
        Num vb;
        if (b->IsFloat())
            vb.f = b->GetFloat(ctx);
        else
            vb.f = (float)b->GetInt(ctx);
        switch (op->kind) {
        case 4:
            type = 2;
            r.f = va.f + vb.f;
            break;
        case 5:
            type = 2;
            r.f = va.f - vb.f;
            break;
        case 6:
            type = 2;
            r.f = va.f * vb.f;
            break;
        case 7:
            type = 2;
            r.f = va.f / vb.f;
            break;
        case 8:
            r.i = va.f == vb.f;
            break;
        case 9:
            r.i = va.f != vb.f;
            break;
        case 10:
            r.i = va.f > vb.f;
            break;
        case 11:
            r.i = va.f < vb.f;
            break;
        case 12:
            r.i = va.f >= vb.f;
            break;
        case 13:
            r.i = va.f <= vb.f;
            break;
        case 14:
            r.i = va.f && vb.f;
            break;
        case 15:
            r.i = va.f || vb.f;
            break;
        }
    } else {
        Num va2;
        va2.i = a->GetInt(ctx);
        Num vb2;
        vb2.i = b->GetInt(ctx);
        switch (op->kind) {
        case 4:
            r.i = va2.i + vb2.i;
            break;
        case 5:
            r.i = va2.i - vb2.i;
            break;
        case 6:
            r.i = va2.i * vb2.i;
            break;
        case 7:
            r.i = va2.i / vb2.i;
            break;
        case 8:
            r.i = va2.i == vb2.i;
            break;
        case 9:
            r.i = va2.i != vb2.i;
            break;
        case 10:
            r.i = va2.i > vb2.i;
            break;
        case 11:
            r.i = va2.i < vb2.i;
            break;
        case 12:
            r.i = va2.i >= vb2.i;
            break;
        case 13:
            r.i = va2.i <= vb2.i;
            break;
        case 14:
            r.i = va2.i && vb2.i;
            break;
        case 15:
            r.i = va2.i || vb2.i;
            break;
        }
    }
    Result *p = (Result *)FUN_00000bcc(12);
    if (p != 0) {
        p->vt = DAT_003b172c;
        p->type = type;
        p->vt = DAT_003b16bc;
        p->val = r.f;
    }
}
