/* HSTMATCH module=hstp_trans_main.prx start=0x0025b7a8 end=0x0025baf0 symbol=__ct__10C_0025b7a8Fi lang=c++ */
/* Reconstruction by an AI agent: port of gimmick_ctor_0024b5a0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
};

struct Model {
    char *name;
};

struct Rig {
    char pad[8];
    void *skel;
};

struct B_000577ec {
    B_000577ec();
    virtual void v0();
    virtual void SetModel(Model *m);
    char pad4[0x88];
    Rig *rig;
    char pad90[0x1b0 - 0x90];
};

struct B_0001f06c {
    B_0001f06c();
    virtual void v0();
    char pad4[0x38];
};

struct ModelVec {
    Model **data;
    unsigned size;
    unsigned cap;
    Model *&operator[](int i) { return data[i]; }
};

struct C_0025b7a8 : B_0001f06c {
    int f3c;
    int f40;
    char pad44[0x50 - 0x44];
    B_000577ec body;
    char pad200[4];
    Model *model;
    int f208;
    int kind;
    Vec4 pos;
    char pad220[0x230 - 0x220];
    Vec4 home;
    int f240;
    int f244;
    char pad248;
    unsigned char f249;
    char pad24a[0x254 - 0x24a];
    unsigned char f254;
    char pad255[3];
    int eff1;
    int eff2;
    int eff3;
    int f264;
    unsigned char f268;
    char pad269[3];
    int f26c;
    int f270;
    C_0025b7a8(int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern int DAT_003a4698[];
extern char *DAT_003a40bc[];
extern char *DAT_003a4258[];
extern char *DAT_003a45fc[];
extern char DAT_003a46cc[];
extern char DAT_003a46d4[];
extern char DAT_003a46dc[];
extern char DAT_003a46e4[];
extern char DAT_003a46ec[];
extern ModelVec DAT_003f3a98;
extern int DAT_003f3aa4;

struct False {};

extern "C" {
int FUN_00014934(const char *a, const char *b);
Model *FUN_00054098(void *mem);
void FUN_0005427c(Model *m, char *name, char *snd, int a, int b, int c, int d);
void FUN_00151f80(ModelVec *v, Model *const *x, False f);
void FUN_00057ff4(B_000577ec *b, int a, char *name, int c, int d);
int FUN_0002fea8(void *skel, char *name);
}

static inline int Find(B_000577ec *b, char *name)
{
    return b->rig->skel != 0 ? FUN_0002fea8(b->rig->skel, name) : -1;
}

static inline void Push(ModelVec *v, Model *const &x)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        FUN_00151f80(v, &x, False());
}

C_0025b7a8::C_0025b7a8(int k) : f3c(0)
{
    model = 0;
    kind = 0;
    f249 = 1;
    f254 = 0;
    f264 = -1;
    f268 = 0;
    f40 = DAT_003a4698[k];
    for (unsigned i = 0; i < DAT_003f3a98.size; i++) {
        if (FUN_00014934(DAT_003a40bc[k], DAT_003f3a98[i]->name) == 0) {
            model = DAT_003f3a98[i];
            break;
        }
    }
    if (model == 0) {
        Model *m = (Model *)operator new(48);
        if (m != 0)
            m = FUN_00054098(m);
        model = m;
        FUN_0005427c(m, DAT_003a40bc[k], DAT_003a4258[k], 0, 0, 0, 0);
        Push(&DAT_003f3a98, model);
    }
    f208 = -1;
    body.SetModel(model);
    f240 = 0;
    kind = k;
    FUN_00057ff4(&body, 0, DAT_003a45fc[k], 0, 0);
    home = pos;
    f244 = 0;
    DAT_003f3aa4++;
    if (kind == 1) {
        eff1 = Find(&body, DAT_003a46cc);
        eff2 = Find(&body, DAT_003a46d4);
        eff3 = Find(&body, DAT_003a46dc);
    } else if (kind == 4 || kind == 2) {
        eff1 = Find(&body, DAT_003a46cc);
    }
    if (kind == 5) {
        f26c = Find(&body, DAT_003a46e4);
        f270 = Find(&body, DAT_003a46ec);
    }
}
