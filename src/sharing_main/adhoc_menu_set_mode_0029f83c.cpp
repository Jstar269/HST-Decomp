/* HSTMATCH module=hstp_trans_main.prx start=0x0029f83c end=0x0029fdb0 symbol=FUN_0029f83c lang=c++ rodata=0x002db1c8 */
/* Reconstruction by an AI agent: port of adhoc_menu_set_mode_0028e074.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/room_block.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

enum { ROOM_PLAYERS = 4, SEQ_INFO_SIZE = 0x458, MENU_TEXT_GROUP = 16 };

struct TwoWords { unsigned v[2]; };
struct FourFloats { float x, y, z, w; };
struct FourBytes { unsigned char a, b, c, d; };
struct HardwareAddress { char b[6]; };
struct PlayerEntry;
extern "C" PlayerEntry *FUN_00296838(PlayerEntry *, const PlayerEntry *);
struct PlayerEntry {
    char bytes[0xf4];
    PlayerEntry();
    PlayerEntry &operator=(const PlayerEntry &other)
    {
        FUN_00296838(this, &other);
        return *this;
    }
};
struct ShortProfile { short v[54]; };

/* The part of the room that the host announces. */
struct RoomInfo {
    unsigned char unk00;
    unsigned char unk01;
    int unk04;
    HardwareAddress address;            /* 0x08 */
    TwoWords unk10;                     /* 0x10 */
    char title[32];                     /* 0x18 */
    char comment[32];                   /* 0x38 */
    FourFloats position;                /* 0x58 */
    FourFloats direction;               /* 0x68 */
    TwoWords scale;                     /* 0x78 */
    int unk80;
    int unk84;
    int players;                        /* 0x88 */
    int unk8c;
    FourBytes unk90;                    /* 0x90 */
    PlayerEntry entries[ROOM_PLAYERS];  /* 0x94 */
    ShortProfile profile;               /* 0x464 */
    unsigned char unk4d0;
    unsigned char unk4d1;
    int unk4d4;
    int unk4d8;
    unsigned char unk4dc;
    int unk4e0;
};
struct Room {
    RoomInfo info;                      /* 0x000 */
    int unk4e4;
    char seq[0x2c02 - 0x4e8];           /* 0x4e8 */
    unsigned char leaving;              /* 0x2c02 */
};

struct List {
    virtual void m0();
    virtual void Show(int off);
    char pad04[0xd8 - 4];
    int columns;                        /* 0xd8 */
    char paddc[0x114 - 0xdc];
    unsigned char wrap;                 /* 0x114 */
};
struct Menu {
    virtual void d0();
    virtual void d1();
    virtual void Refresh();
    char pad004[0x58 - 4];
    List *list;                         /* 0x058 */
    char pad05c[0x150 - 0x5c];
    unsigned char slotHidden[ROOM_PLAYERS]; /* 0x150 */
    char pad154[0x640 - 0x154];
    Room *room;                         /* 0x640 */
    unsigned char singles;              /* 0x644 */
    char pad645[0x1850 - 0x645];
    int mode;                           /* 0x1850 */
    int timer;                          /* 0x1854 */
};
struct ScreenMgr;
struct Adhoc;

extern "C" {
extern char DAT_003eaad8[];
extern Adhoc *DAT_003e1e04;
extern ScreenMgr *DAT_003ea8ec;
TextBank *FUN_001991d4(int);
void FUN_00108f54(void *, int);
void FUN_001118ac(List *, int, int);
void FUN_0011e940(ScreenMgr *, int, const char *, int, int);
void FUN_0011e950(ScreenMgr *, int, const char *, int);
void FUN_001bfc3c(void *, int);
void FUN_001a24ac(void);
void FUN_000bdd78(Adhoc *, int);
bool FUN_000be418(Adhoc *, const HardwareAddress *, int size, const void *data);
void FUN_0029fdb0(Menu *);
}

static inline const char *Message(int index)
{
    return TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), MENU_TEXT_GROUP, index);
}
static inline void HideSlots(Menu *self)
{
    for (int i = 0; i < (self->singles ? 2 : 4); i++)
        self->slotHidden[i] = 1;
}

/* Switches the wireless match menu to another mode and does what the mode starts with. */
extern "C" void FUN_0029f83c(Menu *self, int mode)
{
    List *list;
    self->mode = mode;
    self->timer = 0;
    switch (self->mode) {
    case 0:
        FUN_001118ac(self->list, 0, 0);
        list = self->list;
        list->columns = 2;
        list->wrap = 1;
        FUN_0011e950(DAT_003ea8ec, 3, Message(0), 8);
        FUN_0029fdb0(self);
        HideSlots(self);
        break;
    case 1:
        FUN_00108f54(DAT_003ea8ec, 1);
        FUN_00108f54(self, 0);
        self->Refresh();
        break;
    case 2:
        self->list->Show(1);
        FUN_001bfc3c(DAT_003eaad8, 3);
        self->room->info = self->room->info;
        self->room->leaving = 1;
        FUN_0011e940(DAT_003ea8ec, 3, Message(1), 0, 0);
        break;
    case 3:
        FUN_0011e940(DAT_003ea8ec, 2, Message(6), 0, 0);
        FUN_0029fdb0(self);
        HideSlots(self);
        FUN_000bdd78(DAT_003e1e04, 5);
        break;
    case 4:
        FUN_00108f54(DAT_003ea8ec, 1);
        self->list->Show(1);
        FUN_001a24ac();
        break;
    case 5:
        FUN_0011e940(DAT_003ea8ec, 0, Message(8), 0, 0);
        if (DAT_003e1e04)
            FUN_000be418(DAT_003e1e04, &self->room->info.address, SEQ_INFO_SIZE, self->room->seq);
        break;
    }
}
