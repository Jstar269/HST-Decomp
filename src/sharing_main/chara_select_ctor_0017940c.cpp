/* HSTMATCH module=hstp_trans_main.prx start=0x0017940c end=0x0017a970 symbol=__ct__11CharaSelectFv lang=c++ rodata=0x002d2360 data=0x00387ae8 */
/* Reconstruction by an AI agent: port of chara_select_ctor_0016d194.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the character select screen: works out from the game mode which options, shares and guests the screen
   offers, creates its page and hangs the screen into the running scene. */
#define HST_SHARING_MAIN
#include "hst/chara_select.h"

/* Game modes (DAT_003f39a8). */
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
extern CharaSelect *DAT_003ea858;
extern unsigned char DAT_003eaaf6;
extern int DAT_003f39a8;
extern int DAT_003f39ac;
extern NetScene *DAT_003e1a08;
extern void *DAT_003e1e04;
extern void *DAT_003f344c;
extern char DAT_003b9120[];
extern SaveMenu *DAT_003ea914;
extern unsigned char DAT_003eb0cb;
extern int DAT_003f3aac;
extern MatchSettings DAT_003eb004;
extern GameParts *DAT_003ea8ec;

void FUN_00177f38(const char *format, ...);
int FUN_002bf370(int);
void FUN_002bf498(int *index, float *value, int);
int FUN_0020dd24(void);
void FUN_0017bf54(CharaSelect *);
unsigned char FUN_0025e52c(void);
unsigned char FUN_0025e538(void);
int FUN_0025df78(int table, float value);
PlayerRecord *FUN_0023ce60(void);
SlotOwner *FUN_00187ab0(void *, unsigned);
ChrSelPage *FUN_0018b150(void *);
SelectLight *FUN_0018ac8c(void *);
SaveMenu *FUN_0019c784(void *);
char *FUN_000149a8(char *, const char *);
void FUN_00197ef8(int width, int height);
PictureLoader *FUN_00197fb4(void);
void FUN_0001ef34(void *owner, void *child);

int FUN_001772dc(void);
int FUN_001772fc(void);
int FUN_0017731c(void);
int FUN_00177328(void);
int FUN_00177348(void);
int FUN_00177354(void);
int FUN_00177360(void);
int FUN_00177380(void);
int FUN_001773a0(void);
int FUN_001773c0(void);
SelectEntry *FUN_001773e0(int);
SelectEntry *FUN_00177434(int);
void FUN_0017759c(int);
void FUN_00177620(int);
void FUN_00177750(int);
void FUN_001777c0(int);
void FUN_00177830(int);
void FUN_001778e4(int, int);
void FUN_00177994(int, int);
void FUN_00177a20(int, int);
void FUN_00177ad0(int, int);
unsigned char *FUN_001d0158(int, int);
int FUN_001d00bc(int, int);
void FUN_001d0110(int, int, signed char);
}

/* Kinds of the second row (0 to 4), in the order of the screen. */
extern "C" {
extern int DAT_00387ad4;
extern int DAT_00387ad8;
extern int DAT_00387adc;
extern int DAT_00387ae0;
extern int DAT_00387ae4;
}

void *operator new(unsigned);

enum { SLOT_OWNER_BYTES = 784, PAGE_BYTES = 10800, LIGHT_BYTES = 1456, SAVE_MENU_BYTES = 64, QUIET = -16 };

static inline SlotOwner *NewSlots(unsigned count)
{
    SlotOwner *slots = (SlotOwner *)operator new(SLOT_OWNER_BYTES);
    if (slots != 0)
        slots = FUN_00187ab0(slots, count);
    return slots;
}

static inline ChrSelPage *NewPage(void)
{
    ChrSelPage *page = (ChrSelPage *)operator new(PAGE_BYTES);
    if (page != 0)
        page = FUN_0018b150(page);
    return page;
}

static inline SelectLight *NewLight(void)
{
    SelectLight *light = (SelectLight *)operator new(LIGHT_BYTES);
    if (light != 0)
        light = FUN_0018ac8c(light);
    return light;
}

static inline SaveMenu *NewSaveMenu(void)
{
    SaveMenu *menu = (SaveMenu *)operator new(SAVE_MENU_BYTES);
    if (menu != 0)
        menu = FUN_0019c784(menu);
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
    int chara = DAT_003eb004.guest[0];
    if (side != 0)
        chara = DAT_003eb004.guest[1];
    return chara;
}

/* Whether the rate of a rival belongs to the first grades. */
inline bool CharaSelect::IsClose(int side) const
{
    return FUN_0025df78(DAT_003f3aac, FUN_001773e0(rival[side])->rate) < 9;
}

CharaSelect::CharaSelect()
{
    DAT_003ea858 = this;
    FUN_00177f38("%d", DAT_003eaaf6);
    int index;
    float rate;
    FUN_002bf498(&index, &rate, FUN_002bf370(0));
    FUN_00177f38("Level = %d, Rate = %f\n", index, rate);
    level = index;
    entry = FUN_001773e0;
    unk3ec = FUN_0017759c;
    setCount = FUN_001778e4;
    unk548 = FUN_00177360;
    setLevel = FUN_00177a20;
    unk550 = FUN_001773a0;
    rivals = rival;
    switch (DAT_003f39a8) {
    case MODE_36:
    case MODE_37:
    case MODE_38:
    case MODE_39:
    case MODE_40:
        setChoice = FUN_00177750;
        getChoice = FUN_001772dc;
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
        setChoice = FUN_001777c0;
        getChoice = FUN_001772fc;
        break;
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (DAT_003eaaf6) {
            setChoice = FUN_00177830;
            getChoice = FUN_0017731c;
            setCount = FUN_00177994;
            unk548 = FUN_00177380;
            setLevel = FUN_00177ad0;
            unk550 = FUN_001773c0;
            entry = FUN_00177434;
            unk3ec = FUN_00177620;
        } else {
            setChoice = FUN_001777c0;
            getChoice = FUN_001772fc;
        }
        break;
    default:
        setChoice = FUN_001777c0;
        getChoice = FUN_001772fc;
        break;
    }
    choice[0] = getChoice();
    choice[1] = FUN_00177328();
    for (int i = 0; i < SELECT_CHARAS; i++) {
        SelectEntry *e = entry(i);
        entryLevel[i] = e->level;
        entryCount[i] = e->count;
        entryRate[i] = e->rate;
    }
    unk3c = false;
    unk3c = false;
    unk3f = false;
    switch (DAT_003f39a8) {
    case MODE_55:
    case MODE_56:
        unk3f = true;
        break;
    case MODE_57:
    case MODE_58:
        unk3f = true;
        break;
    }
    switch (DAT_003f39a8) {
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
    switch (DAT_003f39a8) {
    case MODE_39:
    case MODE_46:
        if (FUN_0020dd24())
            unk41 = true;
        break;
    }
    unk42 = false;
    switch (DAT_003f39a8) {
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
        if (FUN_0020dd24())
            unk42 = true;
        break;
    }
    unk94 = false;
    switch (DAT_003f39a8) {
    case MODE_39:
    case MODE_46:
        if (FUN_0020dd24())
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
        if (FUN_0020dd24())
            unk94 = true;
        break;
    }
    unk95 = false;
    switch (DAT_003f39a8) {
    case MODE_39:
    case MODE_46:
    case MODE_63:
    case MODE_64:
    case MODE_55:
    case MODE_56:
    case MODE_57:
    case MODE_58:
        if (FUN_0020dd24())
            unk95 = true;
        break;
    }
    unk43 = false;
    switch (DAT_003f39a8) {
    case MODE_70:
        unk43 = true;
        break;
    }
    unk40 = true;
    switch (DAT_003f39a8) {
    case MODE_64:
    case MODE_66:
        unk40 = false;
        break;
    }
    unk44 = false;
    switch (DAT_003f39a8) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        if (DAT_003eaaf6)
            unk44 = true;
        break;
    }
    unk45 = false;
    switch (DAT_003f39a8) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66:
        unk45 = true;
        break;
    }
    handicap = false;
    handicapLevel = 0;
    switch (DAT_003f39a8) {
    case MODE_63:
    case MODE_64:
    case MODE_65:
    case MODE_66: {
        int asked = HandicapLevel(DAT_003e1a08->rules->flags);
        if (asked > 0) {
            handicap = true;
            handicapLevel = asked;
        }
        break;
    }
    }
    if (handicap)
        FUN_0017bf54(this);
    unk4d = false;
    switch (DAT_003f39a8) {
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
    switch (DAT_003f39a8) {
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
    switch (DAT_003f39a8) {
    case MODE_56:
    case MODE_58:
        sharesPartner = true;
        break;
    }
    sharesSelf = false;
    switch (DAT_003f39a8) {
    case MODE_64:
    case MODE_66:
        switch (DAT_003f39ac) {
        case MODE_67:
            sharesSelf = true;
            break;
        }
        break;
    }
    shareIndex = 0;
    if (shares) {
        switch (DAT_003f39a8) {
        case MODE_63:
        case MODE_64:
        case MODE_65:
        case MODE_66:
            if (DAT_003e1a08 != 0 && DAT_003e1e04 != 0)
                shareIndex = DAT_003e1a08->rules->share;
            break;
        }
    }
    FUN_00177f38("<<< ShareIdx=%d >>>\n", shareIndex);
    shareIndexPartner = 2;
    if (sharesPartner || sharesSelf) {
        switch (DAT_003f39a8) {
        case MODE_64:
        case MODE_66:
            if (DAT_003e1a08 != 0 && DAT_003e1e04 != 0) {
                if (DAT_003e1a08->rules->share == 2)
                    shareIndexPartner = 3;
                else
                    shareIndexPartner = 1;
            }
            break;
        }
    }
    FUN_00177f38("<<< ShareIdxPartner=%d >>>\n", shareIndexPartner);
    unk4c = false;
    switch (DAT_003f39a8) {
    case MODE_REPLAY:
        unk4c = true;
        break;
    case MODE_37:
    case MODE_38:
    case MODE_44:
    case MODE_45:
        if (DAT_003eb0cb)
            unk4c = true;
        break;
    }
    unk5c = 0;
    unk5d = 0;
    switch (DAT_003f39a8) {
    case MODE_44:
    case MODE_45:
        unk5c = FUN_0025e52c();
        unk5d = FUN_0025e538();
        break;
    }
    unk5e = false;
    rival[0] = -1;
    rival[1] = -1;
    switch (DAT_003f39a8) {
    case MODE_37:
    case MODE_38:
        rival[0] = FUN_00177348();
        rival[1] = FUN_00177354();
        if (rival[0] >= 0) {
            if (rival[0] == getChoice()) {
                if (IsClose(0))
                    unk5e = true;
            }
        } else if (rival[1] >= 0) {
            if (rival[1] == FUN_00177328()) {
                if (IsClose(1))
                    unk5e = true;
            }
        }
        break;
    case MODE_39:
    case MODE_40:
        rival[0] = FUN_00177348();
        rival[1] = FUN_00177354();
        break;
    }
    guest[0] = 0;
    guest[1] = 0;
    guests = 0;
    switch (DAT_003f39a8) {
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
    switch (DAT_003f39a8) {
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
        if (FUN_0020dd24())
            unk68 = false;
        break;
    }
    switch (DAT_003f39a8) {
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
        switch (FUN_0023ce60()->players) {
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
    GameParts *parts = DAT_003ea8ec;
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
    kinds.PushBack(DAT_00387ad4);
    kinds.PushBack(DAT_00387ad8);
    kinds.PushBack(DAT_00387adc);
    kinds.PushBack(DAT_00387ae0);
    kinds.PushBack(DAT_00387ae4);
    unk59c = false;
    unk638 = false;
    unk639 = false;
    unk63a = false;
    unk630 = 0;
    FUN_00197ef8(64, 64);
    if (unk44) {
        FUN_00197fb4()->SetCell(FUN_001d0158);
        FUN_00197fb4()->SetRead(FUN_001d00bc);
        FUN_00197fb4()->SetWrite(FUN_001d0110);
    }
    if (DAT_003e1a08 != 0)
        FUN_0001ef34(DAT_003e1a08, this);
    else if (DAT_003f344c != 0)
        FUN_0001ef34(DAT_003f344c, this);
    else
        FUN_0001ef34(DAT_003b9120, this);
    FUN_0001ef34(this, FUN_00197fb4());
    if (DAT_003ea914 == 0)
        FUN_0001ef34(this, NewSaveMenu());
}
