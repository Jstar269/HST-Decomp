/* HSTMATCH module=EBOOT.BIN start=0x00246514 end=0x002471c4 symbol=__ct__10C_002471c4Fi lang=c++ */
/* Reconstruction by an AI agent from the disassembly (same helpers as gimmick_ctor_0024b5a0.cpp); exact match verified; names and types await human review. */
/* Constructor of a thing beside a court that breaks when a ball hits it (basket, surfboard, snowman ...): takes its whole and its
   broken model and its collision model from the lists that all of them share, loads what is missing, looks up the bones of
   its effects, and loads the one extra figure that some of the courts have. */
#include "hst/gimmick_parts.h"

/* Kinds 100 to 136 and 150, 151 share one table each. */
#define FIRST_PROP 100
#define FIRST_EXTRA_PROP 150
#define EXTRA_PROP_SHIFT 137

class C_002471c4 : public B_0001f06c {
public:
    int unk03c;
    char pad040[0xa0 - 0x40];
    Mat4 mat;               /* 0x0a0 */
    B_00056b98 whole;       /* 0x0e0 */
    B_00056b98 broken;      /* 0x290 */
    int unk440;
    char pad444[4];
    Model *hitModel;        /* 0x448 */
    Model *wholeModel;      /* 0x44c */
    Model *brokenModel;     /* 0x450 */
    int kind;               /* 0x454 */
    int entry;              /* 0x458 */
    int unk45c;
    int unk460;
    char pad464;
    bool unk465;
    bool unk466;
    bool unk467;
    char pad468[0x480 - 0x468];
    int number;             /* 0x480 */
    bool unk484;
    char pad485[0x4b0 - 0x485];
    bool unk4b0;
    int unk4b4;
    int unk4b8;
    bool unk4bc;
    bool unk4bd;
    int unk4c0;
    char pad4c4[0x4cc - 0x4c4];
    int effectBones[5];     /* 0x4cc */
    int unk4e0;
    char pad4e4[4];
    bool unk4e8;
    char pad4e9[0x4f0 - 0x4e9];
    int unk4f0;
    C_002471c4(int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern "C" {
int FUN_0002fe80(void *skel, const char *bone);
B_00056b98 *FUN_00056b98(void *mem);
int FUN_00014934(const char *a, const char *b);
Model *FUN_000535d8(void *mem);
void FUN_000537bc(Model *m, const char *file, const char *folder, const char *hits, const char *hitFolder, int c, int d);
void FUN_00146698(Vec<Model *> *v, Model *const *x, False f);
void FUN_000573a0(B_00056b98 *body, int slot, const char *file, int a, int b);
void FUN_0005ec14(B_00056b98 *body, int slot, const char *path, const char *folder, int a, int b, int c, int d);
extern Vec<Model *> DAT_0034a720;       /* whole and broken models */
extern Vec<Model *> DAT_0034a738;       /* collision models */
extern int DAT_0034a744;                /* props alive */
extern B_00056b98 *DAT_0034a748;        /* the extra figure of the court */
extern int DAT_0034a74c;                /* props of kind 100 */
extern int DAT_0034a754;
extern int DAT_0034a758;
extern const char *DAT_002f8c04[];      /* whole models */
extern const char *DAT_002f90e8[];      /* broken models */
extern const char *DAT_002f9360[];      /* folders of the pictures */
extern const char *DAT_002f9660[];      /* motions */
extern const char *DAT_002f9ebc[];
extern const char *DAT_002f9d3c[];      /* motions of the broken model */
extern const char *DAT_002f9fac[];      /* texture animations */
extern const char *DAT_002fa62c[];      /* collision models */
extern const char *DAT_002faca4[];      /* collision data */
extern const char *DAT_002fae5c[];      /* folders of the attributes */
extern const char *DAT_002fafac;        /* the pigeon: model, motion, folder */
extern const char *DAT_002faff8;
extern const char *DAT_002faffc;
extern const char *DAT_002fb040;        /* the dragon */
extern const char *DAT_002fb088;
extern const char *DAT_002fb08c;
extern const char *DAT_002fb0cc;        /* the pupil: model, two motions, two texture animations, folder */
extern const char *DAT_002fb118;
extern const char *DAT_002fb160;
extern const char *DAT_002fb1ac;
extern const char *DAT_002fb1f4;
extern const char *DAT_002fb1f8;
extern Mat4 DAT_002bc410;               /* unit matrix */
extern char DAT_002fb1fc[];             /* "eff01" */
extern char DAT_002fb204[];             /* "cheerA01_Bip01Pelvis" */
extern char DAT_002fb21c[];             /* "cheerB01_Bip01Pelvis" */
extern char DAT_002fb234[];             /* "eff02" */
extern char DAT_002fb23c[];
extern char DAT_002fb244[];
extern char DAT_002fb24c[];             /* "eff05" */
extern char DAT_002fb254[];             /* "Root" */
extern char DAT_002fb25c[];             /* "shadow" */
}

static inline B_00056b98 *NewBody()
{
    B_00056b98 *body = (B_00056b98 *)operator new(sizeof(B_00056b98));
    if (body != 0)
        body = FUN_00056b98(body);
    return body;
}

static inline int FindBone(B_00056b98 *b, const char *name)
{
    return b->rig->skel != 0 ? FUN_0002fe80(b->rig->skel, name) : -1;
}

static inline void Grow(Vec<Model *> *v, Model *const &x, AtEnd) { FUN_00146698(v, &x, False()); }
static inline void Push(Vec<Model *> *v, Model *const &x)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        Grow(v, x, AtEnd());
}

C_002471c4::C_002471c4(int k)
    : unk03c(0), mat(DAT_002bc410), unk440(-1), hitModel(0), wholeModel(0), brokenModel(0), unk45c(-1), unk460(0), unk465(true),
      unk466(true), unk467(false), unk484(true), unk4b0(false), unk4b4(0), unk4b8(0), unk4bc(false), unk4bd(false), unk4c0(-1),
      unk4e0(0), unk4e8(false), unk4f0(0)
{
    int n;
    kind = k;
    if (k < FIRST_EXTRA_PROP)
        n = k - FIRST_PROP;
    else if (k >= FIRST_EXTRA_PROP)
        n = k - EXTRA_PROP_SHIFT;
    entry = n;
    for (int i = 0; i < DAT_0034a720.size; i++) {
        if (FUN_00014934(DAT_002f8c04[n], DAT_0034a720[i]->name) == 0) {
            wholeModel = DAT_0034a720[i];
            break;
        }
    }
    if (wholeModel == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_000535d8(m);
        wholeModel = m;
        FUN_000537bc(m, DAT_002f8c04[n], DAT_002f9360[n], 0, 0, 0, 0);
        Push(&DAT_0034a720, wholeModel);
    }
    for (int i = 0; i < DAT_0034a720.size; i++) {
        if (FUN_00014934(DAT_002f90e8[n], DAT_0034a720[i]->name) == 0) {
            brokenModel = DAT_0034a720[i];
            break;
        }
    }
    if (kind != 150 && kind != 151) {
        if (brokenModel == 0) {
            Model *m = (Model *)operator new(sizeof(Model));
            if (m != 0)
                m = FUN_000535d8(m);
            brokenModel = m;
            FUN_000537bc(m, DAT_002f90e8[n], DAT_002f9360[n], 0, 0, 0, 0);
            Push(&DAT_0034a720, brokenModel);
        }
        broken.SetModel(brokenModel);
        FUN_000573a0(&broken, 0, DAT_002f9d3c[n], 0, 0);
    }
    whole.SetModel(wholeModel);
    if (kind == 113) {
        FUN_000573a0(&whole, 0, DAT_002f9660[n], 0, 0);
        FUN_000573a0(&whole, 1, DAT_002f9ebc[n], 0, 0);
        FUN_0005ec14(&whole, 0, DAT_002f9fac[n], DAT_002f9360[n], 0, 0, 0, 0);
    } else if (kind == 114) {
        FUN_000573a0(&whole, 0, DAT_002f9660[n], 0, 0);
        FUN_000573a0(&whole, 1, DAT_002f9ebc[n], 0, 0);
        FUN_0005ec14(&broken, 0, DAT_002f9fac[n], DAT_002f9360[n], 0, 0, 0, 0);
    } else if (kind == 102) {
        FUN_000573a0(&broken, 1, DAT_002f9ebc[n], 0, 0);
    } else if (kind == 115) {
        FUN_000573a0(&whole, 0, DAT_002f9660[n], 0, 0);
        FUN_000573a0(&whole, 1, DAT_002f9ebc[n], 0, 0);
    } else if (kind == 116) {
        FUN_000573a0(&whole, 0, DAT_002f9660[n], 0, 0);
    }
    for (int i = 0; i < DAT_0034a738.size; i++) {
        if (FUN_00014934(DAT_002fa62c[n], DAT_0034a738[i]->name) == 0) {
            hitModel = DAT_0034a738[i];
            break;
        }
    }
    if (hitModel == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_000535d8(m);
        hitModel = m;
        FUN_000537bc(m, DAT_002fa62c[n], DAT_002fae5c[n], DAT_002faca4[n], DAT_002fae5c[n], 0, 0);
        Push(&DAT_0034a738, hitModel);
    }
    if (kind == 107) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 113) {
        effectBones[0] = FindBone(&broken, DAT_002fb204);
        effectBones[1] = FindBone(&broken, DAT_002fb21c);
    } else if (kind == 111) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 119) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 101) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 114) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 116) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 117) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
    } else if (kind == 118) {
        effectBones[0] = FindBone(&broken, DAT_002fb1fc);
        effectBones[1] = FindBone(&broken, DAT_002fb234);
        effectBones[2] = FindBone(&broken, DAT_002fb23c);
        effectBones[3] = FindBone(&broken, DAT_002fb244);
        effectBones[4] = FindBone(&broken, DAT_002fb24c);
    }
    DAT_0034a744++;
    if (DAT_0034a748 == 0 && kind == 109) {
        DAT_0034a748 = NewBody();
        DAT_0034a748->Load(DAT_002fafac, DAT_002faffc, 0, 0, 0, 0);
        FUN_000573a0(DAT_0034a748, 0, DAT_002faff8, 0, 0);
        DAT_0034a754 = FindBone(DAT_0034a748, DAT_002fb254);
        DAT_0034a758 = FindBone(DAT_0034a748, DAT_002fb25c);
    } else if (DAT_0034a748 == 0 && kind == 111) {
        DAT_0034a748 = NewBody();
        DAT_0034a748->Load(DAT_002fb040, DAT_002fb08c, 0, 0, 0, 0);
        FUN_000573a0(DAT_0034a748, 0, DAT_002fb088, 0, 0);
    } else if (DAT_0034a748 == 0 && kind == 100) {
        DAT_0034a748 = NewBody();
        DAT_0034a748->Load(DAT_002fb0cc, DAT_002fb1f8, 0, 0, 0, 0);
        FUN_000573a0(DAT_0034a748, 0, DAT_002fb118, 0, 0);
        FUN_000573a0(DAT_0034a748, 1, DAT_002fb160, 0, 0);
        FUN_0005ec14(DAT_0034a748, 0, DAT_002fb1ac, DAT_002fb1f8, 0, 0, 0, 0);
        FUN_0005ec14(DAT_0034a748, 1, DAT_002fb1f4, DAT_002fb1f8, 0, 0, 0, 0);
    }
    if (kind == 100) {
        number = DAT_0034a74c;
        DAT_0034a74c++;
    }
}
