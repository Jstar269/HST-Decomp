/* HSTMATCH module=hstp_trans_main.prx start=0x00207fa8 end=0x00208628 symbol=FUN_00207fa8 lang=c++ helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of match_place_rivals_001f98f0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the pointer of the character is passed to the inline twice, the second time by reference, because retail loads it again for the last argument. */
#include "hst/match_profile.h"

struct Prize {
    char pad0000[0x3d4];
    int rival;             /* 0x3d4 */
    int rivalPartner;      /* 0x3d8 */
};

struct SlotProfile {
    short parts[6];           /* 0x00 */
    unsigned char face;       /* 0x0c */
    unsigned char skin;       /* 0x0d */
    char pad0e[0x54 - 0xe];
    char parameters[16];      /* 0x54 */
    unsigned char dani;       /* 0x64 */
    unsigned char unk65;      /* 0x65 */
    unsigned char hand;       /* 0x66 */
    unsigned char aityaku;    /* 0x67 */
    char pad68[0x9c - 0x68];
    bool unk9c;               /* 0x9c */
    bool unk9d;               /* 0x9d */
    bool unk9e;               /* 0x9e */
    char unk9f;
    signed char geta;         /* 0xa0 */
    char pada1[0xcb - 0xa1];
    unsigned char unkcb;      /* 0xcb */
    char name[32];            /* 0xcc */
    char padec[0x101 - 0xec];
    unsigned char unk101;     /* 0x101 */
    char pad102[0x108 - 0x102];
};

struct Slot {
    char pad00[0x18];
    SlotProfile profile;          /* 0x18 */
};

/* Skill of a character for one difficulty. */
struct Skill {
    unsigned char a, b, c;
};

struct Chara {
    short parts[6];             /* 0x00 */
    unsigned char b0c, b0d;
    unsigned char kind;         /* 0x0e */
    char name[16];              /* 0x0f */
    unsigned short nameId;      /* 0x20 */
    char pad22[0x68 - 0x22];
    char key[16];               /* 0x68 */
    short h78, h7a;
    unsigned char b7c;
    Skill skill[4];             /* 0x7d by difficulty */
};

/* Rules of the next match. */
struct MatchRules {
    char pad00[0x44];
    Profile coming;             /* 0x44 */
};

enum Difficulty { DIFFICULTY_1, DIFFICULTY_2, DIFFICULTY_3, DIFFICULTY_4 };

extern "C" {
extern Profile DAT_003eaf8c;            /* the match that is played */
extern MatchRules DAT_003eb004;
extern Slot DAT_003eaaf0[4];
extern const char DAT_00396d3c[], DAT_00396d50[], DAT_00396d5c[], DAT_00396d78[], DAT_00396d84[], DAT_00396d90[],
    DAT_00396d9c[], DAT_00396da8[];
void FUN_0019fb6c(Chara **, Chara **, Profile *);
const char *FUN_0020d294(int, int);
int FUN_00177d88(int, const char *);
void FUN_001cfe64(int idx, const char *name, int id, short a, short b, short c, short d, short e, bool f0, bool f1,
                  bool f2, int i3, int i4, int i5, int i6, const void *p7, int i8, int i9, unsigned char c10, int i11,
                  unsigned char c12, int i13, int i14, bool c15, const Chara *c16);
}
extern "C" static void FUN_001fbc18(...)
{
}

static inline const SlotProfile &At(unsigned i) { return DAT_003eaaf0[i].profile; }

static inline void LogProfile(int player)
{
    const SlotProfile &p = At(player);
    FUN_001fbc18(DAT_00396d3c, player);
    FUN_001fbc18(DAT_00396d50, p.name);
    FUN_001fbc18(DAT_00396d5c, p.parts[0], p.parts[1], p.parts[2], p.parts[3], p.parts[4], p.parts[5]);
    FUN_001fbc18(DAT_00396d78, p.geta);
    FUN_001fbc18(DAT_00396d84, p.dani);
    FUN_001fbc18(DAT_00396d90, p.hand);
    FUN_001fbc18(DAT_00396d9c, p.parameters);
    FUN_001fbc18(DAT_00396da8, p.aityaku);
}

/* `chara` is the same character once more; the function called keeps the pointer. */
static inline void SetPlayer(int index, const Chara *rec, Difficulty level, const Chara *const &chara)
{
    const char *key = rec->key;
    int id = rec->parts[0];
    FUN_001cfe64(index, FUN_0020d294(rec->kind, rec->nameId), id, rec->parts[1], rec->parts[2], rec->parts[3],
                 rec->parts[4], rec->parts[5], false, false, false, rec->skill[level].c, rec->skill[level].a,
                 FUN_00177d88(id, key), rec->h78, key, rec->b7c, 0, 0, rec->skill[level].b, 1,
                 DAT_003eaaf0[index].profile.unkcb, 0, DAT_003eaaf0[index].profile.unk101 != 0, chara);
    LogProfile(index);
}

/* Puts the next opponents into their slots, from the profile of the coming match. */
extern "C" void FUN_00207fa8(Prize *self)
{
    Chara *first = 0;
    Chara *second = 0;
    Difficulty level = DIFFICULTY_4;
    DAT_003eaf8c = DAT_003eb004.coming;
    FUN_0019fb6c(&first, &second, &DAT_003eaf8c);
    int rival = self->rival;
    if (rival != -1)
        SetPlayer(rival, first, level, first);
    int partner = self->rivalPartner;
    if (partner != -1)
        SetPlayer(partner, second, level, second);
}
