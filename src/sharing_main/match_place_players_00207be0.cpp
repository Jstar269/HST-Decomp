/* HSTMATCH module=hstp_trans_main.prx start=0x00207be0 end=0x00207fa8 symbol=FUN_00207be0 lang=c++ helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/FUN_001f9528_001f9528.cpp); exact match verified; names and types await human review. */
/* Put both players of the match into their slots and log their profiles. The log function is empty in this build. */
struct Profile {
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
    char padec[0x108 - 0xec];
};

struct Slot {
    char pad00[0x18];
    Profile profile;          /* 0x18 */
};

struct CharacterRecord {
    unsigned char state;      /* 0x00 */
    char pad01[3];
    float points;             /* 0x04 */
    char pad08[0x38 - 8];
};

struct SaveData {
    int unk00;
    CharacterRecord characters[15];   /* 0x04 */
    CharacterRecord *Record(int i)
    {
        if (i >= 0 && i < 15)
            return &characters[i];
        return 0;
    }
};

struct SaveFile {
    char pad00[0x80];
    SaveData data;            /* 0x80 */
};

struct Character;
struct SettingsEntry;
struct Thresholds;

struct Manager {
    char pad000[0x3cc];
    int first;                /* 0x3cc */
    int second;               /* 0x3d0 */
};

extern "C" {
extern Slot DAT_003eaaf0[4];
extern SaveFile *DAT_003ea8e8;
extern Thresholds *DAT_003f3aac;
extern const char DAT_00396d3c[];     /* "+++ Player%d +++\n" */
extern const char DAT_00396d50[];     /* "Name=%s\n" */
extern const char DAT_00396d5c[];     /* "ID=%d, %d, %d, %d, %d, %d\n" */
extern const char DAT_00396d78[];     /* "Geta=%d\n" */
extern const char DAT_00396d84[];     /* "Dani=%d\n" */
extern const char DAT_00396d90[];     /* "Hand=%d\n" */
extern const char DAT_00396d9c[];     /* "Param=%s\n" */
extern const char DAT_00396da8[];     /* "Aityaku=%d\n" */
void *FUN_00177d4c(void);
int FUN_00177d20(void);
int FUN_002bf370(void *);
void FUN_002bf498(int *, int, int);
SettingsEntry *FUN_001773e0(int);
Character *FUN_0019fc84(int);
int FUN_0025df78(Thresholds *, float);
void FUN_001cf8c4(int, int, SettingsEntry *, unsigned char, int, bool);
void FUN_001cfe64(int idx, const char *name, int id, short a, short b, short c, short d, short e, bool f0, bool f1,
                  bool f2, int i3, int i4, int i5, int i6, const char *p7, int i8, int i9, unsigned char c10, int i11,
                  unsigned char c12, int i13, int i14, unsigned char c15, Character *src);
}

extern "C" static void FUN_001fbc18(...)
{
}

static inline const Profile &At(unsigned i) { return DAT_003eaaf0[i].profile; }

static inline void LogProfile(int player)
{
    const Profile &p = At(player);
    FUN_001fbc18(DAT_00396d3c, player);
    FUN_001fbc18(DAT_00396d50, p.name);
    FUN_001fbc18(DAT_00396d5c, p.parts[0], p.parts[1], p.parts[2], p.parts[3], p.parts[4], p.parts[5]);
    FUN_001fbc18(DAT_00396d78, p.geta);
    FUN_001fbc18(DAT_00396d84, p.dani);
    FUN_001fbc18(DAT_00396d90, p.hand);
    FUN_001fbc18(DAT_00396d9c, p.parameters);
    FUN_001fbc18(DAT_00396da8, p.aityaku);
}

extern "C" void FUN_00207be0(Manager *self)
{
    int total = FUN_002bf370(FUN_00177d4c());
    int unk = 0;
    FUN_002bf498(&unk, 0, total);
    if (self->first != -1) {
        int player = self->first;
        int id = DAT_003eaaf0[player].profile.parts[0];
        FUN_001cf8c4(player, id, FUN_001773e0(id), DAT_003eaaf0[player].profile.unkcb, unk, 0);
        LogProfile(player);
    }
    if (self->second != -1) {
        int player = self->second;
        int id = DAT_003eaaf0[player].profile.parts[0];
        CharacterRecord *record = DAT_003ea8e8->data.Record(id);
        Character *character = FUN_0019fc84(id);
        const Slot &slot = DAT_003eaaf0[player];
        int value = FUN_00177d20();
        int rank = FUN_0025df78(DAT_003f3aac, record->points);
        FUN_001cfe64(player, slot.profile.name, id, DAT_003eaaf0[player].profile.parts[1],
                     DAT_003eaaf0[player].profile.parts[2], DAT_003eaaf0[player].profile.parts[3],
                     DAT_003eaaf0[player].profile.parts[4], DAT_003eaaf0[player].profile.parts[5],
                     DAT_003eaaf0[player].profile.unk9c, DAT_003eaaf0[player].profile.unk9d,
                     DAT_003eaaf0[player].profile.unk9e, unk, value, DAT_003eaaf0[player].profile.unk65, id,
                     slot.profile.parameters, DAT_003eaaf0[player].profile.hand, 0, 0, rank, 1,
                     DAT_003eaaf0[player].profile.unkcb, 0, 0, character);
        LogProfile(player);
    }
}
