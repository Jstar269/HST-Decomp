/* HSTMATCH module=EBOOT.BIN start=0x0016d194 end=0x0016e6f8 symbol=__ct__11CharaSelectFv lang=c++ rodata=0x002c1e68 data=0x002e04e0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the character select screen: works out from the game mode which options, shares and guests the screen
   offers, creates its page and hangs the screen into the running scene. */
#include "hst/chara_select.h"

/* Game modes (DAT_0034a678). */
enum {
    MODE_REPLAY = 3,
    MODE_36 = 36,
    MODE_37,
    MODE_38,
    MODE_39,
    MODE_40,
    MODE_44 = 44,
    MODE_45,
    MODE_46,
    MODE_47,
    MODE_55 = 55,
    MODE_56,
    MODE_57,
    MODE_58,
    MODE_63 = 63,
    MODE_64,
    MODE_65,
    MODE_66,
    MODE_67,
    MODE_70 = 70
};

enum { RULE_HANDICAP_1 = 0x10000, RULE_HANDICAP_2 = 0x20000, RULE_HANDICAP_3 = 0x40000 };

/* Rules of the network game. */
struct NetRules {
    char pad00[0x70];
    int flags;              /* 0x70 */
    char pad74[0x61c - 0x74];
    int share;              /* 0x61c */
};

struct NetScene {
    char pad00[0x40];
    NetRules *rules;
};

/* Settings of the match that the screen starts. */
struct MatchSettings {
    char pad00[0x70];
    signed char guest[2];   /* 0x70 */
};

struct GamePart {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetVolume(int);
};

struct GameParts {
    char pad00[0x54];
    GamePart *part54;
    GamePart **part58;
    GamePart *part5c;
    GamePart *part60;
    GamePart ***part64;
};

struct PictureLoader {
    char pad00[0x7c];
    unsigned char *(*cell)(int, int);
    int (*read)(int, int);
    void (*write)(int, int, signed char);
    void SetCell(unsigned char *(*function)(int, int)) { cell = function; }
    void SetRead(int (*function)(int, int)) { read = function; }
    void SetWrite(void (*function)(int, int, signed char)) { write = function; }
};

struct PlayerRecord {
    char pad000[0x138];
    int players;            /* 0x138 */
};

struct SaveMenu;

extern "C" {
extern CharaSelect *DAT_00341518;
extern unsigned char DAT_003417be;
extern int DAT_0034a678;
extern int DAT_0034a67c;
extern NetScene *DAT_003386c8;
extern void *DAT_00338ac4;
extern void *DAT_0034a114;
extern char DAT_0030fe20[];
extern SaveMenu *DAT_003415d4;
extern unsigned char DAT_00341d93;
extern int DAT_0034a77c;
extern MatchSettings DAT_00341ccc;
extern GameParts *DAT_003415ac;

void FUN_0016e6f8(const char *format, ...);
int FUN_002af920(int);
void FUN_002afa48(int *index, float *value, int);
int FUN_001ff554(void);
void FUN_0016fd08(CharaSelect *);
unsigned char FUN_0024e2f4(void);
unsigned char FUN_0024e300(void);
int FUN_0024dd40(int table, float value);
PlayerRecord *FUN_0022cd60(void);
SlotOwner *FUN_0017b3bc(void *, unsigned);
ChrSelPage *FUN_0017ea5c(void *);
SelectLight *FUN_0017e598(void *);
SaveMenu *FUN_0018ff74(void *);
char *FUN_000149a8(char *, const char *);
void FUN_0018b7ac(int width, int height);
PictureLoader *FUN_0018b804(void);
void FUN_0001f21c(void *owner, void *child);

int FUN_0016b118(void);
int FUN_0016b138(void);
int FUN_0016b158(void);
int FUN_0016b164(void);
int FUN_0016b184(void);
int FUN_0016b190(void);
int FUN_0016b19c(void);
int FUN_0016b1bc(void);
int FUN_0016b1dc(void);
int FUN_0016b1fc(void);
SelectEntry *FUN_0016b21c(int);
SelectEntry *FUN_0016b270(int);
void FUN_0016b3d8(int);
void FUN_0016b45c(int);
void FUN_0016b58c(int);
void FUN_0016b5fc(int);
void FUN_0016b66c(int);
void FUN_0016b720(int, int);
void FUN_0016b7d0(int, int);
void FUN_0016b85c(int, int);
void FUN_0016b90c(int, int);
unsigned char *FUN_001c1f44(int, int);
int FUN_001c1ea8(int, int);
void FUN_001c1efc(int, int, signed char);
}

/* Kinds of the second row (0 to 4), in the order of the screen. */
extern "C" {
extern int DAT_002e04cc;
extern int DAT_002e04d0;
extern int DAT_002e04d4;
extern int DAT_002e04d8;
extern int DAT_002e04dc;
}

void *operator new(unsigned);

enum { SLOT_OWNER_BYTES = 784, PAGE_BYTES = 10800, LIGHT_BYTES = 1456, SAVE_MENU_BYTES = 64, QUIET = -16 };

static inline SlotOwner *NewSlots(unsigned count)
{
    SlotOwner *slots = (SlotOwner *)operator new(SLOT_OWNER_BYTES);
    if (slots != 0)
        slots = FUN_0017b3bc(slots, count);
    return slots;
}

static inline ChrSelPage *NewPage(void)
{
    ChrSelPage *page = (ChrSelPage *)operator new(PAGE_BYTES);
    if (page != 0)
        page = FUN_0017ea5c(page);
    return page;
}

static inline SelectLight *NewLight(void)
{
    SelectLight *light = (SelectLight *)operator new(LIGHT_BYTES);
    if (light != 0)
        light = FUN_0017e598(light);
    return light;
}

static inline SaveMenu *NewSaveMenu(void)
{
    SaveMenu *menu = (SaveMenu *)operator new(SAVE_MENU_BYTES);
    if (menu != 0)
        menu = FUN_0018ff74(menu);
    return menu;
}

/* Handicap that the rules of the network game ask for. */
static inline int HandicapLevel(int flags)
{
    if (flags & RULE_HANDICAP_3)
        return 3;
    if (flags & RULE_HANDICAP_2)
        return 2;
    if (flags & RULE_HANDICAP_1)
        return 1;
    return 0;
}

/* Character that the settings name for one side. */
static inline int GuestOf(int side)
{
    int chara = DAT_00341ccc.guest[0];
    if (side != 0)
        chara = DAT_00341ccc.guest[1];
    return chara;
}

/* Whether the rate of a rival belongs to the first grades. */
inline bool CharaSelect::IsClose(int side) const
{
    return FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(rival[side])->rate) < 9;
}

CharaSelect::CharaSelect()
{
    DAT_00341518 = this;
    FUN_0016e6f8("%d", DAT_003417be);
    int index;
    float rate;
    FUN_002afa48(&index, &rate, FUN_002af920(0));
    FUN_0016e6f8("Level = %d, Rate = %f\n", index, rate);
    level = index;
    entry = FUN_0016b21c;
    unk3ec = FUN_0016b3d8;
    setCount = FUN_0016b720;
    unk548 = FUN_0016b19c;
    setLevel = FUN_0016b85c;
    unk550 = FUN_0016b1dc;
    rivals = rival;
    switch (DAT_0034a678) {
    case MODE_36:
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
        setChoice = FUN_0016b58c;
        getChoice = FUN_0016b118;
        break;
    case MODE_44:
    case MODE_45:
    case MODE_46:
    case MODE_47:
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
    case MODE_70:
        setChoice = FUN_0016b5fc;
        getChoice = FUN_0016b138;
        break;
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (DAT_003417be) {
            setChoice = FUN_0016b66c;
            getChoice = FUN_0016b158;
            setCount = FUN_0016b7d0;
            unk548 = FUN_0016b1bc;
            setLevel = FUN_0016b90c;
            unk550 = FUN_0016b1fc;
            entry = FUN_0016b270;
            unk3ec = FUN_0016b45c;
        } else {
            setChoice = FUN_0016b5fc;
            getChoice = FUN_0016b138;
        }
        break;
    default:
        setChoice = FUN_0016b5fc;
        getChoice = FUN_0016b138;
        break;
    }
    choice[0] = getChoice();
    choice[1] = FUN_0016b164();
    for (int i = 0; i < SELECT_CHARAS; i++) {
        SelectEntry *e = entry(i);
        entryLevel[i] = e->level;
        entryCount[i] = e->count;
        entryRate[i] = e->rate;
    }
    unk3c = false;
    unk3c = false;
    unk3f = false;
    switch (DAT_0034a678) {
    case MODE_55:
    case MODE_56:
        unk3f = true;
        break;
    case MODE_57:
    case MODE_58:
        unk3f = true;
        break;
    }
    switch (DAT_0034a678) {
    case MODE_38:
    case MODE_40:
    case MODE_45:
    case MODE_47:
    case MODE_64:
    case MODE_66:
        unk3e = true;
        break;
    default:
        unk3e = false;
        break;
    }
    unk3d = false;
    unk41 = false;
    switch (DAT_0034a678) {
    case MODE_39:
    case MODE_46:
        if (FUN_001ff554())
            unk41 = true;
        break;
    }
    unk42 = false;
    switch (DAT_0034a678) {
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
        if (FUN_001ff554())
            unk42 = true;
        break;
    }
    unk94 = false;
    switch (DAT_0034a678) {
    case MODE_39:
    case MODE_46:
        if (FUN_001ff554())
            unk94 = true;
        break;
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
        unk94 = true;
        break;
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (FUN_001ff554())
            unk94 = true;
        break;
    }
    unk95 = false;
    switch (DAT_0034a678) {
    case MODE_39:
    case MODE_46:
    case MODE_63:
    case MODE_64:
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
        if (FUN_001ff554())
            unk95 = true;
        break;
    }
    unk43 = false;
    switch (DAT_0034a678) {
    case MODE_70:
        unk43 = true;
        break;
    }
    unk40 = true;
    switch (DAT_0034a678) {
    case MODE_64:
    case MODE_66:
        unk40 = false;
        break;
    }
    unk44 = false;
    switch (DAT_0034a678) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (DAT_003417be)
            unk44 = true;
        break;
    }
    unk45 = false;
    switch (DAT_0034a678) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        unk45 = true;
        break;
    }
    handicap = false;
    handicapLevel = 0;
    switch (DAT_0034a678) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66: {
        int asked = HandicapLevel(DAT_003386c8->rules->flags);
        if (asked > 0) {
            handicap = true;
            handicapLevel = asked;
        }
        break;
    }
    }
    if (handicap)
        FUN_0016fd08(this);
    unk4d = false;
    switch (DAT_0034a678) {
    case MODE_36:
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
    case MODE_44:
    case MODE_45:
    case MODE_46:
    case MODE_47:
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        unk4d = true;
        break;
    }
    shares = false;
    switch (DAT_0034a678) {
    case MODE_36:
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
    case MODE_46:
    case MODE_47:
    case MODE_65:
    case MODE_66:
        shares = true;
        break;
    }
    sharesPartner = false;
    switch (DAT_0034a678) {
    case MODE_56:
    case MODE_58:
        sharesPartner = true;
        break;
    }
    sharesSelf = false;
    switch (DAT_0034a678) {
    case MODE_64:
    case MODE_66:
        switch (DAT_0034a67c) {
        case MODE_67:
            sharesSelf = true;
            break;
        }
        break;
    }
    shareIndex = 0;
    if (shares) {
        switch (DAT_0034a678) {
        case MODE_63:
        case MODE_64:
        case MODE_65:
        case MODE_66:
            if (DAT_003386c8 != 0 && DAT_00338ac4 != 0)
                shareIndex = DAT_003386c8->rules->share;
            break;
        }
    }
    FUN_0016e6f8("<<< ShareIdx=%d >>>\n", shareIndex);
    shareIndexPartner = 2;
    if (sharesPartner || sharesSelf) {
        switch (DAT_0034a678) {
        case MODE_64:
        case MODE_66:
            if (DAT_003386c8 != 0 && DAT_00338ac4 != 0) {
                if (DAT_003386c8->rules->share == 2)
                    shareIndexPartner = 3;
                else
                    shareIndexPartner = 1;
            }
            break;
        }
    }
    FUN_0016e6f8("<<< ShareIdxPartner=%d >>>\n", shareIndexPartner);
    unk4c = false;
    switch (DAT_0034a678) {
    case MODE_REPLAY:
        unk4c = true;
        break;
    case MODE_37:
    case MODE_38:
    case MODE_44:
    case MODE_45:
        if (DAT_00341d93)
            unk4c = true;
        break;
    }
    unk5c = 0;
    unk5d = 0;
    switch (DAT_0034a678) {
    case MODE_44:
    case MODE_45:
        unk5c = FUN_0024e2f4();
        unk5d = FUN_0024e300();
        break;
    }
    unk5e = false;
    rival[0] = -1;
    rival[1] = -1;
    switch (DAT_0034a678) {
    case MODE_37:
    case MODE_38:
        rival[0] = FUN_0016b184();
        rival[1] = FUN_0016b190();
        if (rival[0] >= 0) {
            if (rival[0] == getChoice()) {
                if (IsClose(0))
                    unk5e = true;
            }
        } else if (rival[1] >= 0) {
            if (rival[1] == FUN_0016b164()) {
                if (IsClose(1))
                    unk5e = true;
            }
        }
        break;
    case MODE_39:
    case MODE_40:
        rival[0] = FUN_0016b184();
        rival[1] = FUN_0016b190();
        break;
    }
    guest[0] = 0;
    guest[1] = 0;
    guests = 0;
    switch (DAT_0034a678) {
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
        for (int side = 0; side < 2; side++) {
            int chara = GuestOf(side);
            switch (chara) {
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 20:
                guest[guests] = chara;
                guests++;
                break;
            case 17:
            case 18:
            case 19:
                break;
            }
        }
        break;
    }
    unk68 = true;
    switch (DAT_0034a678) {
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
    case MODE_44:
    case MODE_45:
    case MODE_46:
    case MODE_47:
    case MODE_57:
    case MODE_58:
    case MODE_55:
    case MODE_56:
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (FUN_001ff554())
            unk68 = false;
        break;
    }
    switch (DAT_0034a678) {
    case MODE_44:
    case MODE_45:
    case MODE_46:
    case MODE_47:
    case MODE_57:
    case MODE_58:
        players = 3;
        break;
    case MODE_36:
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
    case MODE_55:
    case MODE_56:
        switch (FUN_0022cd60()->players) {
        case 0:
            players = 0;
            break;
        case 2:
            players = 2;
            break;
        default:
            players = 1;
            break;
        }
        break;
    default:
        players = 1;
        break;
    }
    slots = NewSlots(4);
    page = NewPage();
    light = NewLight();
    unk90 = 0;
    if (unk3f) {
        unk70 = 23;
        unk74 = 0;
    } else {
        unk70 = 1;
        unk74 = 0;
    }
    unk180 = 0;
    unk184 = 0;
    unk188 = 0;
    unk18c = 0;
    unk190 = 0;
    unk194 = 0;
    unk7c = 0;
    unk19c = 0;
    unk634 = -1;
    unk6c = 0;
    unk78 = 0;
    unk96 = 0;
    unk580 = 0;
    FUN_000149a8(name, "");
    unk570 = 0;
    unk588 = 0;
    GameParts *parts = DAT_003415ac;
    if (parts != 0) {
        parts->part54->SetVolume(QUIET);
        (*parts->part58)->SetVolume(QUIET);
        parts->part5c->SetVolume(QUIET);
        parts->part60->SetVolume(QUIET);
        (**parts->part64)->SetVolume(QUIET);
    }
    unk560 = 0;
    unk564 = 0;
    unk568 = 0;
    unk1d4 = 0;
    unk56c = 1;
    unk584 = 0;
    unk5b8 = 0;
    kindCount = SELECT_KINDS;
    kinds.Reserve(SELECT_KINDS);
    kinds.PushBack(DAT_002e04cc);
    kinds.PushBack(DAT_002e04d0);
    kinds.PushBack(DAT_002e04d4);
    kinds.PushBack(DAT_002e04d8);
    kinds.PushBack(DAT_002e04dc);
    unk59c = false;
    unk638 = false;
    unk639 = false;
    unk63a = false;
    unk630 = 0;
    FUN_0018b7ac(64, 64);
    if (unk44) {
        FUN_0018b804()->SetCell(FUN_001c1f44);
        FUN_0018b804()->SetRead(FUN_001c1ea8);
        FUN_0018b804()->SetWrite(FUN_001c1efc);
    }
    if (DAT_003386c8 != 0)
        FUN_0001f21c(DAT_003386c8, this);
    else if (DAT_0034a114 != 0)
        FUN_0001f21c(DAT_0034a114, this);
    else
        FUN_0001f21c(DAT_0030fe20, this);
    FUN_0001f21c(this, FUN_0018b804());
    if (DAT_003415d4 == 0)
        FUN_0001f21c(this, NewSaveMenu());
}
