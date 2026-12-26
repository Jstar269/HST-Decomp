/* HSTMATCH module=EBOOT.BIN start=0x001bfdd0 end=0x001c02e0 symbol=FUN_001bfdd0 lang=c++ rodata=0x002c62a4 helpers=FUN_001be424@0x001be424-0x001be450 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Gives the player an item: sets the "have" state of one entry of the table the kind names, or adds to the invitation
   and money counters within their limits. */
enum {
    HAVE_NEW = 4,           /* 4 and 5 both mean "owned" */
    PLAYERS = 15, ITEMS = 640, COURTS = 21, UMPIRES = 8, CAMERAS = 10, MUSIC = 10, VOICES = 15, JUDGES = 10,
    WALLPAPERS = 10, RECORDS = 40, STAMPS = 12
};

enum ItemKind {
    KIND_CHARACTER, KIND_RACKET, KIND_SHOES, KIND_WEAR, KIND_COSTUME, KIND_COURT, KIND_UMPIRE, KIND_REPLAY_CAMERA,
    KIND_CD_MUSIC, KIND_CD_VOICE, KIND_CD_JUDGE, KIND_WALLPAPER, KIND_INVITATION, KIND_STAMP, KIND_MONEY, KIND_RECORD,
    KIND_SET
};

struct CharacterEntry {
    unsigned char have;     /* 0x00 */
    char pad01[0x38 - 0x01];
};

struct CostumeEntry {
    unsigned char have;     /* 0x00 */
    char pad01;
};

struct StampEntry {
    unsigned char have;     /* 0x00 */
    char pad01[4];
};

struct RecordEntry {
    unsigned char mode;     /* 0x00 */
    char pad01[0x14 - 0x01];
};

struct ItemTable {
    int money;                              /* 0x0000 */
    CharacterEntry characters[PLAYERS];     /* 0x0004 */
    CostumeEntry costumes[ITEMS];           /* 0x034c */
    unsigned char rackets[ITEMS];           /* 0x084c */
    unsigned char shoes[ITEMS];             /* 0x0acc */
    unsigned char wear[ITEMS];              /* 0x0d4c */
    unsigned char courts[COURTS];           /* 0x0fcc */
    unsigned char umpires[UMPIRES];         /* 0x0fe1 */
    unsigned char cameras[CAMERAS];         /* 0x0fe9 */
    unsigned char music[MUSIC];             /* 0x0ff3 */
    unsigned char voices[VOICES];           /* 0x0ffd */
    unsigned char judges[JUDGES];           /* 0x100c */
    unsigned char wallpapers[WALLPAPERS];   /* 0x1016 */
    int invitations;                        /* 0x1020 */
    int unk1024;
    char pad1028[0x1058 - 0x1028];
    RecordEntry records[RECORDS];           /* 0x1058 */
    char pad1378[0x3444 - 0x1378];
    StampEntry stamps[STAMPS];              /* 0x3444 */

    CharacterEntry *GetCharacter(int i)
    {
        if (i >= 0 && i < PLAYERS)
            return &characters[i];
        return 0;
    }
    CostumeEntry *GetCostume(int i)
    {
        if (i >= 0 && i < ITEMS)
            return &costumes[i];
        return 0;
    }
    unsigned char *GetRacket(int i)
    {
        if (i >= 0 && i < ITEMS)
            return &rackets[i];
        return 0;
    }
    unsigned char *GetShoes(int i)
    {
        if (i >= 0 && i < ITEMS)
            return &shoes[i];
        return 0;
    }
    unsigned char *GetWear(int i)
    {
        if (i >= 0 && i < ITEMS)
            return &wear[i];
        return 0;
    }
    unsigned char *GetCourt(int i)
    {
        if (i >= 0 && i < COURTS)
            return &courts[i];
        return 0;
    }
    unsigned char *GetUmpire(int i)
    {
        if (i >= 0 && i < UMPIRES)
            return &umpires[i];
        return 0;
    }
    unsigned char *GetCamera(int i)
    {
        if (i >= 0 && i < CAMERAS)
            return &cameras[i];
        return 0;
    }
    unsigned char *GetMusic(int i)
    {
        if (i >= 0 && i < MUSIC)
            return &music[i];
        return 0;
    }
    unsigned char *GetVoice(int i)
    {
        if (i >= 0 && i < VOICES)
            return &voices[i];
        return 0;
    }
    unsigned char *GetJudge(int i)
    {
        if (i >= 0 && i < JUDGES)
            return &judges[i];
        return 0;
    }
    unsigned char *GetWallpaper(int i)
    {
        if (i >= 0 && i < WALLPAPERS)
            return &wallpapers[i];
        return 0;
    }
    RecordEntry *GetRecord(int i)
    {
        if (i >= 0 && i < RECORDS)
            return &records[i];
        return 0;
    }
    StampEntry *GetStamp(int i)
    {
        if (i >= 0 && i < STAMPS)
            return &stamps[i];
        return 0;
    }
};

struct Profile {
    char pad00[0x80];
    ItemTable items;                        /* 0x80 */
};

extern "C" {
static void FUN_001be424(...) { }
extern Profile *DAT_003415a8;
extern int DAT_002e9d20, DAT_002e9d24;      /* limits of the money */
extern int DAT_002e9d38, DAT_002e9d3c;      /* limits of the invitations */
extern const char DAT_002c6358[];           /* "Syotai+%d=%d" */
extern const char DAT_002c6368[];           /* "Money+%d=%d\n" */
extern const char DAT_002ea010[], DAT_002ea028[], DAT_002ea038[], DAT_002ea048[], DAT_002ea058[], DAT_002ea06c[];
void FUN_001bbab8(CharacterEntry *entry);
void FUN_001bbd30(RecordEntry *entry, int mode, int);
void FUN_001bf62c(ItemTable *self, int index, int have);
void FUN_001bfa44(ItemTable *self, int index, int have);
}

inline int Clamp(int value, const int &low, const int &high)
{
    return value < low ? low : !(value > high) ? value : high;
}

inline bool IsOwned(unsigned char have) { return (unsigned)(have - HAVE_NEW) < 2; }

extern "C" void FUN_001bfdd0(ItemTable *self, int kind, int index, int have)
{
    switch (kind) {
    case KIND_CHARACTER:
        FUN_001bf62c(self, index, have);
        break;
    case KIND_RACKET: {
        unsigned char *entry = self->GetRacket(index);
        if (entry)
            *entry = have;
        break;
    }
    case KIND_SHOES: {
        unsigned char *entry = self->GetShoes(index);
        if (entry)
            *entry = have;
        break;
    }
    case KIND_WEAR: {
        unsigned char *entry = self->GetWear(index);
        if (entry)
            *entry = have;
        break;
    }
    case KIND_COSTUME: {
        CostumeEntry *entry = self->GetCostume(index);
        if (entry) {
            entry->have = have;
            if (IsOwned(have) && DAT_003415a8) {
                for (int i = 0; i < PLAYERS; i++)
                    FUN_001bbab8(DAT_003415a8->items.GetCharacter(i));
            }
        }
        break;
    }
    case KIND_COURT: {
        unsigned char *entry = self->GetCourt(index);
        if (entry)
            *entry = have;
        break;
    }
    case KIND_UMPIRE: {
        unsigned char *entry = self->GetUmpire(index);
        if (entry)
            *entry = have;
        break;
    }
    case KIND_REPLAY_CAMERA: {
        unsigned char *entry = self->GetCamera(index);
        if (entry) {
            *entry = have;
            FUN_001be424(DAT_002ea010, index, have);
        }
        break;
    }
    case KIND_CD_MUSIC: {
        unsigned char *entry = self->GetMusic(index);
        if (entry) {
            *entry = have;
            FUN_001be424(DAT_002ea028, index, have);
        }
        break;
    }
    case KIND_CD_VOICE: {
        unsigned char *entry = self->GetVoice(index);
        if (entry) {
            *entry = have;
            FUN_001be424(DAT_002ea038, index, have);
        }
        break;
    }
    case KIND_CD_JUDGE: {
        unsigned char *entry = self->GetJudge(index);
        if (entry) {
            *entry = have;
            FUN_001be424(DAT_002ea048, index, have);
        }
        break;
    }
    case KIND_WALLPAPER: {
        unsigned char *entry = self->GetWallpaper(index);
        if (entry) {
            *entry = have;
            FUN_001be424(DAT_002ea058, index, have);
        }
        break;
    }
    case KIND_INVITATION:
        self->invitations = Clamp(self->invitations + index, DAT_002e9d38, DAT_002e9d3c);
        FUN_001be424(DAT_002c6358, index, self->invitations);
        break;
    case KIND_STAMP: {
        StampEntry *entry = self->GetStamp(index);
        if (entry) {
            entry->have = have;
            FUN_001be424(DAT_002ea06c, index, have);
        }
        break;
    }
    case KIND_MONEY:
        self->money += index;
        self->money = Clamp(self->money, DAT_002e9d20, DAT_002e9d24);
        FUN_001be424(DAT_002c6368, index, self->money);
        break;
    case KIND_RECORD: {
        RecordEntry *entry = self->GetRecord(index);
        if (entry)
            FUN_001bbd30(entry, have, 0);
        break;
    }
    case KIND_SET:
        FUN_001bfa44(self, index, have);
        break;
    }
}
