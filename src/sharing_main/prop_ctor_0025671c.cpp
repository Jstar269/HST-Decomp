/* HSTMATCH module=hstp_trans_main.prx start=0x0025671c end=0x002573cc symbol=__ct__10C_002573ccFi lang=c++ */
/* Reconstruction by an AI agent: port of prop_ctor_00246514.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of a thing beside a court that breaks when a ball hits it (basket, surfboard, snowman ...): takes its whole and its
   broken model and its collision model from the lists that all of them share, loads what is missing, looks up the bones of
   its effects, and loads the one extra figure that some of the courts have. */
#include "hst/gimmick_parts.h"

/* Kinds 100 to 136 and 150, 151 share one table each. */
#define FIRST_PROP 100
#define FIRST_EXTRA_PROP 150
#define EXTRA_PROP_SHIFT 137

class C_002573cc : public B_0001f06c {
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
    C_002573cc(int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern "C" {
int FUN_0002fea8(void *skel, const char *bone);
B_00056b98 *FUN_000577ec(void *mem);
int FUN_00014934(const char *a, const char *b);
Model *FUN_00054098(void *mem);
void FUN_0005427c(Model *m, const char *file, const char *folder, const char *hits, const char *hitFolder, int c, int d);
void FUN_00151f80(Vec<Model *> *v, Model *const *x, False f);
void FUN_00057ff4(B_00056b98 *body, int slot, const char *file, int a, int b);
void FUN_0005fa04(B_00056b98 *body, int slot, const char *path, const char *folder, int a, int b, int c, int d);
extern Vec<Model *> DAT_003f3a50;       /* whole and broken models */
extern Vec<Model *> DAT_003f3a68;       /* collision models */
extern int DAT_003f3a74;                /* props alive */
extern B_00056b98 *DAT_003f3a78;        /* the extra figure of the court */
extern int DAT_003f3a7c;                /* props of kind 100 */
extern int DAT_003f3a84;
extern int DAT_003f3a88;
extern const char *DAT_003a15dc[];      /* whole models */
extern const char *DAT_003a1ac0[];      /* broken models */
extern const char *DAT_003a1d38[];      /* folders of the pictures */
extern const char *DAT_003a2038[];      /* motions */
extern const char *DAT_003a2894[];
extern const char *DAT_003a2714[];      /* motions of the broken model */
extern const char *DAT_003a2984[];      /* texture animations */
extern const char *DAT_003a3004[];      /* collision models */
extern const char *DAT_003a367c[];      /* collision data */
extern const char *DAT_003a3834[];      /* folders of the attributes */
extern const char *DAT_003a3984;        /* the pigeon: model, motion, folder */
extern const char *DAT_003a39d0;
extern const char *DAT_003a39d4;
extern const char *DAT_003a3a18;        /* the dragon */
extern const char *DAT_003a3a60;
extern const char *DAT_003a3a64;
extern const char *DAT_003a3aa4;        /* the pupil: model, two motions, two texture animations, folder */
extern const char *DAT_003a3af0;
extern const char *DAT_003a3b38;
extern const char *DAT_003a3b84;
extern const char *DAT_003a3bcc;
extern const char *DAT_003a3bd0;
extern Mat4 DAT_002cc260;               /* unit matrix */
extern char DAT_003a3bd4[];             /* "eff01" */
extern char DAT_003a3bdc[];             /* "cheerA01_Bip01Pelvis" */
extern char DAT_003a3bf4[];             /* "cheerB01_Bip01Pelvis" */
extern char DAT_003a3c0c[];             /* "eff02" */
extern char DAT_003a3c14[];
extern char DAT_003a3c1c[];
extern char DAT_003a3c24[];             /* "eff05" */
extern char DAT_003a3c2c[];             /* "Root" */
extern char DAT_003a3c34[];             /* "shadow" */
}

static inline B_00056b98 *NewBody()
{
    B_00056b98 *body = (B_00056b98 *)operator new(sizeof(B_00056b98));
    if (body != 0)
        body = FUN_000577ec(body);
    return body;
}

static inline int FindBone(B_00056b98 *b, const char *name)
{
    return b->rig->skel != 0 ? FUN_0002fea8(b->rig->skel, name) : -1;
}

static inline void Grow(Vec<Model *> *v, Model *const &x, AtEnd) { FUN_00151f80(v, &x, False()); }
static inline void Push(Vec<Model *> *v, Model *const &x)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        Grow(v, x, AtEnd());
}

C_002573cc::C_002573cc(int k)
    : unk03c(0), mat(DAT_002cc260), unk440(-1), hitModel(0), wholeModel(0), brokenModel(0), unk45c(-1), unk460(0), unk465(true),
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
    for (int i = 0; i < DAT_003f3a50.size; i++) {
        if (FUN_00014934(DAT_003a15dc[n], DAT_003f3a50[i]->name) == 0) {
            wholeModel = DAT_003f3a50[i];
            break;
        }
    }
    if (wholeModel == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_00054098(m);
        wholeModel = m;
        FUN_0005427c(m, DAT_003a15dc[n], DAT_003a1d38[n], 0, 0, 0, 0);
        Push(&DAT_003f3a50, wholeModel);
    }
    for (int i = 0; i < DAT_003f3a50.size; i++) {
        if (FUN_00014934(DAT_003a1ac0[n], DAT_003f3a50[i]->name) == 0) {
            brokenModel = DAT_003f3a50[i];
            break;
        }
    }
    if (kind != 150 && kind != 151) {
        if (brokenModel == 0) {
            Model *m = (Model *)operator new(sizeof(Model));
            if (m != 0)
                m = FUN_00054098(m);
            brokenModel = m;
            FUN_0005427c(m, DAT_003a1ac0[n], DAT_003a1d38[n], 0, 0, 0, 0);
            Push(&DAT_003f3a50, brokenModel);
        }
        broken.SetModel(brokenModel);
        FUN_00057ff4(&broken, 0, DAT_003a2714[n], 0, 0);
    }
    whole.SetModel(wholeModel);
    if (kind == 113) {
        FUN_00057ff4(&whole, 0, DAT_003a2038[n], 0, 0);
        FUN_00057ff4(&whole, 1, DAT_003a2894[n], 0, 0);
        FUN_0005fa04(&whole, 0, DAT_003a2984[n], DAT_003a1d38[n], 0, 0, 0, 0);
    } else if (kind == 114) {
        FUN_00057ff4(&whole, 0, DAT_003a2038[n], 0, 0);
        FUN_00057ff4(&whole, 1, DAT_003a2894[n], 0, 0);
        FUN_0005fa04(&broken, 0, DAT_003a2984[n], DAT_003a1d38[n], 0, 0, 0, 0);
    } else if (kind == 102) {
        FUN_00057ff4(&broken, 1, DAT_003a2894[n], 0, 0);
    } else if (kind == 115) {
        FUN_00057ff4(&whole, 0, DAT_003a2038[n], 0, 0);
        FUN_00057ff4(&whole, 1, DAT_003a2894[n], 0, 0);
    } else if (kind == 116) {
        FUN_00057ff4(&whole, 0, DAT_003a2038[n], 0, 0);
    }
    for (int i = 0; i < DAT_003f3a68.size; i++) {
        if (FUN_00014934(DAT_003a3004[n], DAT_003f3a68[i]->name) == 0) {
            hitModel = DAT_003f3a68[i];
            break;
        }
    }
    if (hitModel == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_00054098(m);
        hitModel = m;
        FUN_0005427c(m, DAT_003a3004[n], DAT_003a3834[n], DAT_003a367c[n], DAT_003a3834[n], 0, 0);
        Push(&DAT_003f3a68, hitModel);
    }
    if (kind == 107) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 113) {
        effectBones[0] = FindBone(&broken, DAT_003a3bdc);
        effectBones[1] = FindBone(&broken, DAT_003a3bf4);
    } else if (kind == 111) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 119) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 101) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 114) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 116) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 117) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
    } else if (kind == 118) {
        effectBones[0] = FindBone(&broken, DAT_003a3bd4);
        effectBones[1] = FindBone(&broken, DAT_003a3c0c);
        effectBones[2] = FindBone(&broken, DAT_003a3c14);
        effectBones[3] = FindBone(&broken, DAT_003a3c1c);
        effectBones[4] = FindBone(&broken, DAT_003a3c24);
    }
    DAT_003f3a74++;
    if (DAT_003f3a78 == 0 && kind == 109) {
        DAT_003f3a78 = NewBody();
        DAT_003f3a78->Load(DAT_003a3984, DAT_003a39d4, 0, 0, 0, 0);
        FUN_00057ff4(DAT_003f3a78, 0, DAT_003a39d0, 0, 0);
        DAT_003f3a84 = FindBone(DAT_003f3a78, DAT_003a3c2c);
        DAT_003f3a88 = FindBone(DAT_003f3a78, DAT_003a3c34);
    } else if (DAT_003f3a78 == 0 && kind == 111) {
        DAT_003f3a78 = NewBody();
        DAT_003f3a78->Load(DAT_003a3a18, DAT_003a3a64, 0, 0, 0, 0);
        FUN_00057ff4(DAT_003f3a78, 0, DAT_003a3a60, 0, 0);
    } else if (DAT_003f3a78 == 0 && kind == 100) {
        DAT_003f3a78 = NewBody();
        DAT_003f3a78->Load(DAT_003a3aa4, DAT_003a3bd0, 0, 0, 0, 0);
        FUN_00057ff4(DAT_003f3a78, 0, DAT_003a3af0, 0, 0);
        FUN_00057ff4(DAT_003f3a78, 1, DAT_003a3b38, 0, 0);
        FUN_0005fa04(DAT_003f3a78, 0, DAT_003a3b84, DAT_003a3bd0, 0, 0, 0, 0);
        FUN_0005fa04(DAT_003f3a78, 1, DAT_003a3bcc, DAT_003a3bd0, 0, 0, 0, 0);
    }
    if (kind == 100) {
        number = DAT_003f3a7c;
        DAT_003f3a7c++;
    }
}
