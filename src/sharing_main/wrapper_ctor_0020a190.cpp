/* HSTMATCH module=hstp_trans_main.prx start=0x0020a190 end=0x0020a274 symbol=FUN_0020a190 lang=c++ */
/* Clone of src/eboot/wrapper_ctor_001fba78.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct PartObj_0020a190 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5(int);
    char pad04[0x74];
    float unk78;
};

struct ModelRes_0020a190 {
    char pad00[0x24];
    int unk24;
};

struct PartRec_0020a190 {
    int idx;
    char *name;
    int out;
};

struct WrapperObj_0020a190 {
    void *vtable;
    char pad04[0x50];
    PartObj_0020a190 *parts[1];
    ModelRes_0020a190 *model;
    unsigned char unk5c;
};

extern "C" {
extern char *DAT_00396dfc[];
extern PartRec_0020a190 DAT_00396e0c[];
extern float DAT_00396df4;
extern char DAT_00396e18[];
extern char DAT_003b285c[];

void FUN_0010873c();
void FUN_00109a44(void *, char *, int);
void FUN_00108e6c(void *, float);
PartObj_0020a190 *FUN_00109304(void *, char *, int);
ModelRes_0020a190 *FUN_00108124(PartObj_0020a190 *, char *);
void FUN_00108dac(void *);
}

extern "C" WrapperObj_0020a190 *FUN_0020a190(WrapperObj_0020a190 *o)
{
    FUN_0010873c();
    o->vtable = DAT_003b285c;
    FUN_00109a44(o, DAT_00396e18, 0);
    FUN_00108e6c(o, DAT_00396df4 - 100.0f);
    for (int i = 0; i < 1; i++) {
        o->parts[i] = FUN_00109304(o, DAT_00396dfc[i], 0);
        o->parts[i]->m5(-256);
    }
    for (int j = 0; j < 1; j++) {
        PartRec_0020a190 *r = &DAT_00396e0c[j];
        ModelRes_0020a190 *q = FUN_00108124(o->parts[r->idx], r->name);
        o->model = q;
        if (q != 0) {
            r->out = q->unk24;
        }
    }
    o->parts[0]->unk78 = 0.5f;
    o->unk5c = 0;
    FUN_00108dac(o);
    return o;
}
