/* HSTMATCH module=hstp_trans_main.prx start=0x000c8b9c end=0x000cb0a8 symbol=__ct__10C_000c8b9cFv lang=c++ data=0x0037c5d0 */
/* Reconstruction by an AI agent: port of effect_scene_ctor_000c5118.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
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
class C_00065884 {
public:
    char rows[16];
    C_00065884();
    ~C_00065884();
};
class C_0005c658 {
public:
    char data[704];
    C_0005c658(int kind);
};
struct Loader;
class C_000550a0;
class C_000c8b9c;
class V_000c7800;
struct GutsEffect;

struct Skeleton;
extern "C" int FUN_0002fea8(Skeleton *, const char *);
struct ModelData {
    char pad00[8];
    Skeleton *skeleton;
    int FindBone(const char *name) const { return skeleton ? FUN_0002fea8(skeleton, name) : -1; }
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
void FUN_000cb244(const char *, ...);
extern int DAT_003da704;
extern Loader DAT_003b7ebc;
extern Game *DAT_003e19f0;
extern PlayerSetup DAT_003eaaf0[PLAYER_COUNT];
extern const int DAT_0037c55c;
extern const int DAT_0037c560;
extern const int DAT_0037c564;
extern const int DAT_0037c568;
extern const int DAT_0037c56c;
extern const int DAT_0037c570;
extern const int DAT_0037c574;
extern const int DAT_0037c578;
extern const int DAT_0037c57c;
extern const int DAT_0037c580;
extern const int DAT_0037c584;
extern const int DAT_0037c588;
extern const int DAT_0037c58c;
extern const int DAT_0037c590;
extern const int DAT_0037c594;
extern const int DAT_0037c598;
extern const int DAT_0037c59c;
extern const int DAT_0037c5a0;
extern const int DAT_0037c5a4;
extern const int DAT_0037c5a8;
extern const int DAT_0037c5ac;
extern const int DAT_0037c5b0;
extern const int DAT_0037c5b4;
extern const int DAT_0037c5b8;
extern const int DAT_0037c5bc;
extern const int DAT_0037c5c0;
extern const int DAT_0037c5c4;
extern const int DAT_0037c5c8;
extern const int DAT_0037c5cc;

void FUN_0001c5f4(Loader *, const char *);
void FUN_0001c73c(Loader *);
void FUN_0001ef34(C_000c8b9c *, void *);
void FUN_0005505c(C_000550a0 *, const int *, Tag);
bool FUN_00065ab8(C_00065884 *, const char *, int, const char *);
int FUN_00065fa4(C_00065884 *);
int FUN_00065fac(C_00065884 *, int);
int FUN_00066038(C_00065884 *, int, int);
const char *FUN_000661a8(C_00065884 *, int, int);
void FUN_00003268(S_00004138 *, const char *);
void FUN_000cb0f8(V_000c7800 *, const GutsEffect &);
void FUN_000cb408(C_000c8b9c *);
void FUN_000cb870(C_000c8b9c *);
void FUN_000cbbbc(C_000c8b9c *);
void FUN_000cbc80(C_000c8b9c *);
void FUN_000cbd18(C_000c8b9c *);
void FUN_000cbd60(C_000c8b9c *);
void FUN_000cbd8c(C_000c8b9c *);
void FUN_000cbdfc(C_000c8b9c *);
}

/* Growable array of effect ids. */
class C_000550a0 {
public:
    int *data;
    unsigned size;
    unsigned capacity;
    C_000550a0() {}
    ~C_000550a0();
    void PushBack(const int &x) { PushBack(x, Tag()); }
    void PushBack(const int &x, Tag)
    {
        if (size < capacity) {
            size++;
            data[size - 1] = x;
        } else {
            FUN_0005505c(this, &x, Tag());
        }
    }
};
class T_000c777c : public C_000550a0 {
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
extern "C" InsertResult FUN_000d98e0(void *, const StrIdPair &);
class T_000c787c {
public:
    int rep[4];
    T_000c787c();
    ~T_000c787c();
    InsertResult Insert(const StrIdPair &x) { return FUN_000d98e0(this, x); }
};
class T_000c7790 {
public:
    int rep[4];
    T_000c7790();
    InsertResult Insert(const StrIdPair &x) { return FUN_000d98e0(this, x); }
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

class C_000c8b9c : public B_0001f06c {
public:
    void *member3c;
    void *member40;
    void *member44;
    void *member48;
    void *member4c;
    void *member50;
    void *member54;
    void *member58;
    C_0005c658 *member5c;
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
    C_000c8b9c();
    virtual ~C_000c8b9c();
    void ResetSlots()
    {
        int i;
        for (i = 0; i < SLOT_COUNT; i++)
            slotsA[i] = 0;
        for (i = 0; i < SLOT_COUNT; i++)
            slotsB[i] = 0;
    }
};

C_000c8b9c::C_000c8b9c() : objects(0), objectCount(0), objectCapacity(0)
{
    member5c = new C_0005c658(DAT_003da704);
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
    FUN_000cbdfc(this);
    ResetSlots();
    FUN_0001c5f4(&DAT_003b7ebc, "game/800_effect/010_effect_particle.xb");
    FUN_000cbd18(this);
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0001c5f4(&DAT_003b7ebc, "game/800_effect/020_effect_gimmickparticle.xb");
    FUN_000cbd60(this);
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0001ef34(this, member44);
    FUN_0001c5f4(&DAT_003b7ebc, "game/800_effect/100_effect.xb");
    FUN_000cbbbc(this);
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0001c5f4(&DAT_003b7ebc, "game/800_effect/200_effect2.xb");
    FUN_000cbc80(this);
    FUN_000cb870(this);
    FUN_000cb408(this);
    int i;
    {
        C_00065884 table;
        bool readflag = FUN_00065ab8(&table, "data/menu/game_eff/gutseffect.csv", 1, ",");
        if (!readflag) {
            FUN_000cb244("assertion \"%s\" failed: file \"%s\", line %d\n", "readflag", "Effect.cpp", 135);
            for (;;) {}
        }
        for (i = 0; i < FUN_00065fa4(&table); i++) {
            GutsEffect effect;
            int cells = FUN_00065fac(&table, i);
            int slot = FUN_00066038(&table, i, COLUMN_SLOT);
            FUN_00003268(&effect.name, FUN_000661a8(&table, i, COLUMN_NAME));
            if (FUN_00066038(&table, i, COLUMN_FIRST_ID) == -1) {
                for (int id = FUN_00066038(&table, i, COLUMN_FIRST_ID + 1); id <= FUN_00066038(&table, i, COLUMN_FIRST_ID + 2); id++)
                    effect.ids.PushBack(id);
            } else {
                for (int column = COLUMN_FIRST_ID; column < cells; column++) {
                    int id = FUN_00066038(&table, i, column);
                    if (id == -1)
                        break;
                    effect.ids.PushBack(id);
                }
            }
            if (slot == GUTS_DEFAULT_SLOT)
                FUN_000cb0f8(&gutsEffects[GUTS_LIST_COUNT - 1], effect);
            else
                FUN_000cb0f8(&gutsEffects[slot], effect);
        }
    }
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_000cbd8c(this);
    effectIds.Insert(EffectIdPair(Str("re_pc00_di02"), DAT_0037c55c));
    effectIds.Insert(EffectIdPair(Str("re_pc00_di_set02"), DAT_0037c560));
    effectIds.Insert(EffectIdPair(Str("re_pc01_di_set01"), DAT_0037c564));
    effectIds.Insert(EffectIdPair(Str("re_pc01_di_set02"), DAT_0037c568));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di02"), DAT_0037c56c));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di_set01"), DAT_0037c570));
    effectIds.Insert(EffectIdPair(Str("re_pc02_di_set02"), DAT_0037c574));
    effectIds.Insert(EffectIdPair(Str("re_pc03_di_set01"), DAT_0037c578));
    effectIds.Insert(EffectIdPair(Str("re_pc04_di_set01"), DAT_0037c57c));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di01"), DAT_0037c580));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di_set01"), DAT_0037c584));
    effectIds.Insert(EffectIdPair(Str("re_pc05_di_set02"), DAT_0037c588));
    effectIds.Insert(EffectIdPair(Str("re_pc06_di02"), DAT_0037c58c));
    effectIds.Insert(EffectIdPair(Str("re_pc07_di01"), DAT_0037c590));
    effectIds.Insert(EffectIdPair(Str("re_pc09_di_set02"), DAT_0037c594));
    effectIds.Insert(EffectIdPair(Str("re_pc10_di_set01"), DAT_0037c598));
    effectIds.Insert(EffectIdPair(Str("re_pc11_di_set02"), DAT_0037c59c));
    effectIds.Insert(EffectIdPair(Str("re_pc12_gu_set01"), DAT_0037c5a0));
    effectIds.Insert(EffectIdPair(Str("re_pc12_di_set01"), DAT_0037c5a4));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di01"), DAT_0037c5a8));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di_set01"), DAT_0037c5ac));
    effectIds.Insert(EffectIdPair(Str("re_pc13_di_set02"), DAT_0037c5b0));
    effectIds.Insert(EffectIdPair(Str("re_pc14_di_set02"), DAT_0037c5b4));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di03_f"), DAT_0037c5b8));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di03_m"), DAT_0037c5bc));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set01_f"), DAT_0037c5c0));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set01_m"), DAT_0037c5c4));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set02_f"), DAT_0037c5c8));
    effectIds.Insert(EffectIdPair(Str("re_pc999_di_set02_m"), DAT_0037c5cc));

    for (i = 0; i < PLAYER_COUNT; i++) {
        Player *player = DAT_003e19f0->players[i];
        if (player == 0)
            continue;
        if (player->chara == 0)
            continue;
        Model *model = player->chara->model;
        if (model == 0)
            continue;
        if (DAT_003eaaf0[i].hand == HAND_RIGHT) {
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
        if (DAT_003eaaf0[i].hand == HAND_RIGHT) {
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
