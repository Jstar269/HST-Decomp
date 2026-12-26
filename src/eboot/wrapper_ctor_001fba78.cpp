/* HSTMATCH module=EBOOT.BIN start=0x001fba78 end=0x001fbb5c symbol=FUN_001fba78 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct PartObj_001fba78 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5(int);
    char pad04[0x74];
    float unk78;
};

struct ModelRes_001fba78 {
    char pad00[0x24];
    int unk24;
};

struct PartRec_001fba78 {
    int idx;
    char *name;
    int out;
};

struct WrapperObj_001fba78 {
    void *vtable;
    char pad04[0x50];
    PartObj_001fba78 *parts[1];
    ModelRes_001fba78 *model;
    unsigned char unk5c;
};

extern "C" {
extern char *DAT_002eedc0[];
extern PartRec_001fba78 DAT_002eedd0[];
extern float DAT_002eedb8;
extern char DAT_002eeddc[];
extern char DAT_00309590[];

void FUN_00102e38();
void FUN_00104118(void *, char *, int);
void FUN_00103540(void *, float);
PartObj_001fba78 *FUN_001039d8(void *, char *, int);
ModelRes_001fba78 *FUN_001026b8(PartObj_001fba78 *, char *);
void FUN_00103480(void *);
}

extern "C" WrapperObj_001fba78 *FUN_001fba78(WrapperObj_001fba78 *o)
{
    FUN_00102e38();
    o->vtable = DAT_00309590;
    FUN_00104118(o, DAT_002eeddc, 0);
    FUN_00103540(o, DAT_002eedb8 - 100.0f);
    for (int i = 0; i < 1; i++) {
        o->parts[i] = FUN_001039d8(o, DAT_002eedc0[i], 0);
        o->parts[i]->m5(-256);
    }
    for (int j = 0; j < 1; j++) {
        PartRec_001fba78 *r = &DAT_002eedd0[j];
        ModelRes_001fba78 *q = FUN_001026b8(o->parts[r->idx], r->name);
        o->model = q;
        if (q != 0) {
            r->out = q->unk24;
        }
    }
    o->parts[0]->unk78 = 0.5f;
    o->unk5c = 0;
    FUN_00103480(o);
    return o;
}
