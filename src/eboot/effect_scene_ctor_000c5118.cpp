/* HSTMATCH module=EBOOT.BIN start=0x000c5118 end=0x000c75f4 symbol=__ct__10C_000c5118Fv lang=c++ data=0x002d5b8c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
/* Effect scene constructor: loads the four effect archives, reads the "guts effect" table into per-kind lists, fills
   the name-to-id map of the serve effects and looks up the effect bones of every player's model. */
#include "hst/player_setup.h"
#pragma inline_depth(8)
#pragma exceptions off

enum {
    SLOT_COUNT = 10,
    PLAYER_COUNT = 4,
    GUTS_LIST_COUNT = 16,
    GUTS_DEFAULT_SLOT = 999,       /* table value that selects the last list */
    HAND_RIGHT = 1,
    COLUMN_SLOT = 0,
    COLUMN_NAME = 1,
    COLUMN_FIRST_ID = 2
};

struct Tag {};
class S_00004138 {
public:
    int rep[3];
    S_00004138(const char *s);
    S_00004138();
    S_00004138(const S_00004138 &o);
    ~S_00004138();
};
typedef S_00004138 Str;

/* Text table reader. */
class C_000649c0 {
public:
    char rows[16];
    C_000649c0();
    ~C_000649c0();
};
class C_0005b9d0 {
public:
    char data[704];
    C_0005b9d0(int kind);
};
struct Loader;
class C_00054554;
class C_000c5118;
class V_000c7800;
struct GutsEffect;

struct Skeleton;
extern "C" int FUN_0002fe80(Skeleton *, const char *);
struct ModelData {
    char pad00[8];
    Skeleton *skeleton;
    int FindBone(const char *name) const { return skeleton ? FUN_0002fe80(skeleton, name) : -1; }
};
struct Model {
    char pad00[140];
    ModelData *data;
    int FindBone(const char *name) const { return data->FindBone(name); }
};
struct Chara { char pad00[88]; Model *model; };
struct Player { char pad00[1468]; Chara *chara; };
struct Game { char pad00[112]; Player *players[PLAYER_COUNT]; };
struct StrIdTree;
struct StrIdPair;
struct InsertResult { void *node; bool inserted; };

extern "C" {
extern int DAT_003313c4;
extern Loader DAT_0030ebf4;
extern Game *DAT_003386b0;
extern PlayerSetup DAT_003417b8[PLAYER_COUNT];
extern const int DAT_002d5b18;
extern const int DAT_002d5b1c;
extern const int DAT_002d5b20;
extern const int DAT_002d5b24;
extern const int DAT_002d5b28;
extern const int DAT_002d5b2c;
extern const int DAT_002d5b30;
extern const int DAT_002d5b34;
extern const int DAT_002d5b38;
extern const int DAT_002d5b3c;
extern const int DAT_002d5b40;
extern const int DAT_002d5b44;
extern const int DAT_002d5b48;
extern const int DAT_002d5b4c;
extern const int DAT_002d5b50;
extern const int DAT_002d5b54;
extern const int DAT_002d5b58;
extern const int DAT_002d5b5c;
extern const int DAT_002d5b60;
extern const int DAT_002d5b64;
extern const int DAT_002d5b68;
extern const int DAT_002d5b6c;
extern const int DAT_002d5b70;
extern const int DAT_002d5b74;
extern const int DAT_002d5b78;
extern const int DAT_002d5b7c;
extern const int DAT_002d5b80;
extern const int DAT_002d5b84;
extern const int DAT_002d5b88;

void FUN_0001ca58(Loader *, const char *);
void FUN_0001cb88(Loader *);
void FUN_0001f21c(C_000c5118 *, void *);
void FUN_00054510(C_00054554 *, const int *, Tag);
bool FUN_00064bf4(C_000649c0 *, const char *, int, const char *);
int FUN_000650e0(C_000649c0 *);
int FUN_000650e8(C_000649c0 *, int);
int FUN_00065104(C_000649c0 *, int, int);
const char *FUN_0006517c(C_000649c0 *, int, int);
void FUN_00003268(S_00004138 *, const char *);
void FUN_000c7644(V_000c7800 *, const GutsEffect &);
void FUN_000c7928(C_000c5118 *);
void FUN_000c7cd0(C_000c5118 *);
void FUN_000c801c(C_000c5118 *);
void FUN_000c80e0(C_000c5118 *);
void FUN_000c8178(C_000c5118 *);
void FUN_000c81c0(C_000c5118 *);
void FUN_000c81ec(C_000c5118 *);
void FUN_000c825c(C_000c5118 *);
}

/* Growable array of effect ids. */
class C_00054554 {
public:
    int *data;
    unsigned size;
    unsigned capacity;
    C_00054554() {}
    ~C_00054554();
    void PushBack(const int &x) { PushBack(x, Tag()); }
    void PushBack(const int &x, Tag)
    {
        if (size < capacity) {
            size++;
            data[size - 1] = x;
        } else {
            FUN_00054510(this, &x, Tag());
        }
    }
};
class T_000c777c : public C_00054554 {
public:
    T_000c777c();
};
struct GutsEffect {
    S_00004138 name;
    T_000c777c ids;
};
class V_000c7800 {
public:
    GutsEffect *data;
    unsigned size;
    unsigned capacity;
    V_000c7800();
    ~V_000c7800();
};

/* Map from a name to an id. */
struct StrIdTemp {
    S_00004138 name;
    int id;
    StrIdTemp(const S_00004138 &n, const int &i) : name(n), id(i) {}
};
typedef StrIdTemp EffectIdPair;
typedef StrIdTemp BoneIdPair;
struct StrIdPair {
    S_00004138 name;
    int id;
    StrIdPair(const StrIdTemp &o) : name(o.name), id(o.id) {}
};
extern "C" InsertResult FUN_000d5bf0(void *, const StrIdPair &);
class T_000c787c {
public:
    int rep[4];
    T_000c787c();
    ~T_000c787c();
    InsertResult Insert(const StrIdPair &x) { return FUN_000d5bf0(this, x); }
};
class T_000c7790 {
public:
    int rep[4];
    T_000c7790();
    InsertResult Insert(const StrIdPair &x) { return FUN_000d5bf0(this, x); }
};

/* Effect bones of one player. */
struct EffectBones {
    int spine;
    int head;
    int swingFoot;
    int otherFoot;
    int headTop;
    int neck;
    int pelvis;
    int rightToe;
    int leftToe;
};

class B_0001f06c {
public:
    B_0001f06c();
    virtual ~B_0001f06c();
    char pad04[56];
};

class C_000c5118 : public B_0001f06c {
public:
    void *member3c;
    void *member40;
    void *member44;
    void *member48;
    void *member4c;
    void *member50;
    void *member54;
    void *member58;
    C_0005b9d0 *member5c;
    char pad60[16];
    void *member70;
    void *member74;
    void *member78;
    char pad7c[72];
    EffectBones bones[PLAYER_COUNT];
    char pad154[16];
    void *slotsA[SLOT_COUNT];
    void *slotsB[SLOT_COUNT];
    void **objects;
    unsigned objectCount;
    unsigned objectCapacity;
    void *selected;
    unsigned char flag1c4;
    int current;
    int previous;
    void *table1d0;
    void *block1d4;
    void *member1d8;
    void *member1dc;
    T_000c787c boneIds[PLAYER_COUNT];
    V_000c7800 gutsEffects[GUTS_LIST_COUNT];
    T_000c7790 effectIds;
    int unk2f0;
    unsigned char flag2f4;
    C_000c5118();
    virtual ~C_000c5118();
    void ResetSlots()
    {
        int i;
        for (i = 0; i < SLOT_COUNT; i++)
            slotsA[i] = 0;
        for (i = 0; i < SLOT_COUNT; i++)
            slotsB[i] = 0;
    }
};

C_000c5118::C_000c5118() : objects(0), objectCount(0), objectCapacity(0)
{
    member5c = new C_0005b9d0(DAT_003313c4);
    member70 = 0;
    member74 = 0;
    member78 = 0;
    flag2f4 = 0;
    flag1c4 = 0;
    current = -1;
    previous = -1;
    selected = 0;
    member1d8 = 0;
    member1dc = 0;
    member44 = 0;
    member3c = 0;
    member40 = 0;
    member48 = 0;
    member50 = 0;
    member54 = 0;
    member58 = 0;
    member4c = 0;
    member1dc = 0;
    member1d8 = 0;
    table1d0 = 0;
    block1d4 = 0;
    FUN_000c825c(this);
    ResetSlots();
    FUN_0001ca58(&DAT_0030ebf4, "game/800_effect/010_effect_particle.xb");
    FUN_000c8178(this);
    FUN_0001cb88(&DAT_0030ebf4);
    FUN_0001ca58(&DAT_0030ebf4, "game/800_effect/020_effect_gimmickparticle.xb");
    FUN_000c81c0(this);
    FUN_0001cb88(&DAT_0030ebf4);
    FUN_0001f21c(this, member44);
    FUN_0001ca58(&DAT_0030ebf4, "game/800_effect/100_effect.xb");
    FUN_000c801c(this);
    FUN_0001cb88(&DAT_0030ebf4);
    FUN_0001ca58(&DAT_0030ebf4, "game/800_effect/200_effect2.xb");
    FUN_000c80e0(this);
    FUN_000c7cd0(this);
    FUN_000c7928(this);
    int i;
    {
        C_000649c0 table;
        FUN_00064bf4(&table, "data/menu/game_eff/gutseffect.csv", 1, ",");
        for (i = 0; i < FUN_000650e0(&table); i++) {
            GutsEffect effect;
            int cells = FUN_000650e8(&table, i);
            int slot = FUN_00065104(&table, i, COLUMN_SLOT);
            FUN_00003268(&effect.name, FUN_0006517c(&table, i, COLUMN_NAME));
            if (FUN_00065104(&table, i, COLUMN_FIRST_ID) == -1) {
                for (int id = FUN_00065104(&table, i, COLUMN_FIRST_ID + 1); id <= FUN_00065104(&table, i, COLUMN_FIRST_ID + 2); id++)
                    effect.ids.PushBack(id);
            } else {
                for (int column = COLUMN_FIRST_ID; column < cells; column++) {
                    int id = FUN_00065104(&table, i, column);
                    if (id == -1)
                        break;
                    effect.ids.PushBack(id);
                }
            }
            if (slot == GUTS_DEFAULT_SLOT)
                FUN_000c7644(&gutsEffects[GUTS_LIST_COUNT - 1], effect);
            else
                FUN_000c7644(&gutsEffects[slot], effect);
        }
    }
    FUN_0001cb88(&DAT_0030ebf4);
    FUN_000c81ec(this);
    effectIds.Insert(EffectIdPair(Str("re_pc00_di02"), DAT_002d5b18));
    effectIds.Insert(EffectIdPair(Str("re_pc00_di_set02"), DAT_002d5b1c));
    effectIds.Insert(EffectIdPair(Str("re_pc01_di_set01"), DAT_002d5b20));
    effectIds.Insert(EffectIdPair(Str("re_pc01_di_set02"), DAT_002d5b24));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di02"), DAT_002d5b28));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di_set01"), DAT_002d5b2c));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di_set02"), DAT_002d5b30));
    effectIds.Insert(EffectIdPair(Str("re_pc03_di_set01"), DAT_002d5b34));
    effectIds.Insert(EffectIdPair(Str("re_pc04_di_set01"), DAT_002d5b38));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di01"), DAT_002d5b3c));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di_set01"), DAT_002d5b40));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di_set02"), DAT_002d5b44));
    effectIds.Insert(EffectIdPair(Str("re_pc06_di02"), DAT_002d5b48));
    effectIds.Insert(EffectIdPair(Str("re_pc07_di01"), DAT_002d5b4c));
    effectIds.Insert(EffectIdPair(Str("re_pc09_di_set02"), DAT_002d5b50));
    effectIds.Insert(EffectIdPair(Str("re_pc10_di_set01"), DAT_002d5b54));
    effectIds.Insert(EffectIdPair(Str("re_pc11_di_set02"), DAT_002d5b58));
    effectIds.Insert(EffectIdPair(Str("re_pc12_gu_set01"), DAT_002d5b5c));
    effectIds.Insert(EffectIdPair(Str("re_pc12_di_set01"), DAT_002d5b60));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di01"), DAT_002d5b64));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di_set01"), DAT_002d5b68));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di_set02"), DAT_002d5b6c));
    effectIds.Insert(EffectIdPair(Str("re_pc14_di_set02"), DAT_002d5b70));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di03_f"), DAT_002d5b74));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di03_m"), DAT_002d5b78));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set01_f"), DAT_002d5b7c));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set01_m"), DAT_002d5b80));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set02_f"), DAT_002d5b84));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set02_m"), DAT_002d5b88));

    for (i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003386b0->players[i];
        if (player == 0)
            continue;
        if (player->chara == 0)
            continue;
        Model *model = player->chara->model;
        if (model == 0)
            continue;
        if (DAT_003417b8[i].hand == HAND_RIGHT) {
            bones[i].swingFoot = model->FindBone("Bip01LFoot");
            bones[i].otherFoot = model->FindBone("Bip01RFoot");
        } else {
            bones[i].swingFoot = model->FindBone("Bip01RFoot");
            bones[i].otherFoot = model->FindBone("Bip01LFoot");
        }
        bones[i].spine = model->FindBone("Bip01Spine1");
        bones[i].head = model->FindBone("Bip01Head");
        bones[i].headTop = model->FindBone("Bip01Head");
        bones[i].pelvis = model->FindBone("Bip01Pelvis");
        bones[i].neck = model->FindBone("Bip01Neck");
        bones[i].rightToe = model->FindBone("Bip01RToe0");
        bones[i].leftToe = model->FindBone("Bip01LToe0");
        if (DAT_003417b8[i].hand == HAND_RIGHT) {
            boneIds[i].Insert(BoneIdPair(Str("Bip01LToe0"), model->FindBone("Bip01LToe0")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RToe0"), model->FindBone("Bip01RToe0")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RFoot"), model->FindBone("Bip01RFoot")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LFoot"), model->FindBone("Bip01LFoot")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RHand9racket00"), model->FindBone("Bip01RHand9racket00")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LHand9racket00"), model->FindBone("Bip01LHand9racket00")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RThigh"), model->FindBone("Bip01RThigh")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LThigh"), model->FindBone("Bip01LThigh")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LCalf"), model->FindBone("Bip01LCalf")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RCalf"), model->FindBone("Bip01RCalf")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RHand"), model->FindBone("Bip01RHand")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LHand"), model->FindBone("Bip01LHand")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Neck"), model->FindBone("Bip01Neck")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Spine"), model->FindBone("Bip01Spine")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Pelvis"), model->FindBone("Bip01Pelvis")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Spine1"), model->FindBone("Bip01Spine1")));
        } else {
            boneIds[i].Insert(BoneIdPair(Str("Bip01LToe0"), model->FindBone("Bip01RToe0")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RToe0"), model->FindBone("Bip01LToe0")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RFoot"), model->FindBone("Bip01LFoot")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LFoot"), model->FindBone("Bip01RFoot")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RHand9racket00"), model->FindBone("Bip01LHand9racket00")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LHand9racket00"), model->FindBone("Bip01RHand9racket00")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RThigh"), model->FindBone("Bip01LThigh")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LThigh"), model->FindBone("Bip01RThigh")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LCalf"), model->FindBone("Bip01RCalf")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RCalf"), model->FindBone("Bip01LCalf")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01RHand"), model->FindBone("Bip01LHand")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01LHand"), model->FindBone("Bip01RHand")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Neck"), model->FindBone("Bip01Neck")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Spine"), model->FindBone("Bip01Spine")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Pelvis"), model->FindBone("Bip01Pelvis")));
            boneIds[i].Insert(BoneIdPair(Str("Bip01Spine1"), model->FindBone("Bip01Spine1")));
        }
    }
}
