/* HSTMATCH module=EBOOT.BIN start=0x001f9528 end=0x001f98f0 symbol=FUN_001f9528 lang=c++ helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Clone of src/sharing_main/match_place_players_00207be0.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern Slot DAT_003417b8[4];
extern SaveFile *DAT_003415a8;
extern Thresholds *DAT_0034a77c;
extern const char DAT_002eed00[];     /* "+++ Player%d +++\n" */
extern const char DAT_002eed14[];     /* "Name=%s\n" */
extern const char DAT_002eed20[];     /* "ID=%d, %d, %d, %d, %d, %d\n" */
extern const char DAT_002eed3c[];     /* "Geta=%d\n" */
extern const char DAT_002eed48[];     /* "Dani=%d\n" */
extern const char DAT_002eed54[];     /* "Hand=%d\n" */
extern const char DAT_002eed60[];     /* "Param=%s\n" */
extern const char DAT_002eed6c[];     /* "Aityaku=%d\n" */
void *FUN_0016bb88(void);
int FUN_0016bb5c(void);
int FUN_002af920(void *);
void FUN_002afa48(int *, int, int);
SettingsEntry *FUN_0016b21c(int);
Character *FUN_00193474(int);
int FUN_0024dd40(Thresholds *, float);
void FUN_001c16b0(int, int, SettingsEntry *, unsigned char, int, bool);
void FUN_001c1c50(int idx, const char *name, int id, short a, short b, short c, short d, short e, bool f0, bool f1,
                  bool f2, int i3, int i4, int i5, int i6, const char *p7, int i8, int i9, unsigned char c10, int i11,
                  unsigned char c12, int i13, int i14, unsigned char c15, Character *src);
}

extern "C" static void FUN_001ef3f8(...)
{
}

static inline const Profile &At(unsigned i) { return DAT_003417b8[i].profile; }

static inline void LogProfile(int player)
{
    const Profile &p = At(player);
    FUN_001ef3f8(DAT_002eed00, player);
    FUN_001ef3f8(DAT_002eed14, p.name);
    FUN_001ef3f8(DAT_002eed20, p.parts[0], p.parts[1], p.parts[2], p.parts[3], p.parts[4], p.parts[5]);
    FUN_001ef3f8(DAT_002eed3c, p.geta);
    FUN_001ef3f8(DAT_002eed48, p.dani);
    FUN_001ef3f8(DAT_002eed54, p.hand);
    FUN_001ef3f8(DAT_002eed60, p.parameters);
    FUN_001ef3f8(DAT_002eed6c, p.aityaku);
}

extern "C" void FUN_001f9528(Manager *self)
{
    int total = FUN_002af920(FUN_0016bb88());
    int unk = 0;
    FUN_002afa48(&unk, 0, total);
    if (self->first != -1) {
        int player = self->first;
        int id = DAT_003417b8[player].profile.parts[0];
        FUN_001c16b0(player, id, FUN_0016b21c(id), DAT_003417b8[player].profile.unkcb, unk, 0);
        LogProfile(player);
    }
    if (self->second != -1) {
        int player = self->second;
        int id = DAT_003417b8[player].profile.parts[0];
        CharacterRecord *record = DAT_003415a8->data.Record(id);
        Character *character = FUN_00193474(id);
        const Slot &slot = DAT_003417b8[player];
        int value = FUN_0016bb5c();
        int rank = FUN_0024dd40(DAT_0034a77c, record->points);
        FUN_001c1c50(player, slot.profile.name, id, DAT_003417b8[player].profile.parts[1],
                     DAT_003417b8[player].profile.parts[2], DAT_003417b8[player].profile.parts[3],
                     DAT_003417b8[player].profile.parts[4], DAT_003417b8[player].profile.parts[5],
                     DAT_003417b8[player].profile.unk9c, DAT_003417b8[player].profile.unk9d,
                     DAT_003417b8[player].profile.unk9e, unk, value, DAT_003417b8[player].profile.unk65, id,
                     slot.profile.parameters, DAT_003417b8[player].profile.hand, 0, 0, rank, 1,
                     DAT_003417b8[player].profile.unkcb, 0, 0, character);
        LogProfile(player);
    }
}
