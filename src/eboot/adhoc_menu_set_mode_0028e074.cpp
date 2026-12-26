/* HSTMATCH module=EBOOT.BIN start=0x0028e074 end=0x0028e5e8 symbol=FUN_0028e074 lang=c++ rodata=0x002cab94 */
/* Reconstruction by an AI agent from the disassembly (menu layout after titleinfo_menu_update_0028e750.cpp); exact match verified; names and types await human review. */
#include "hst/room_block.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

enum { ROOM_PLAYERS = 4, SEQ_INFO_SIZE = 0x458, MENU_TEXT_GROUP = 16 };

struct TwoWords { unsigned v[2]; };
struct FourFloats { float x, y, z, w; };
struct FourBytes { unsigned char a, b, c, d; };
struct HardwareAddress { char b[6]; };
struct PlayerEntry;
extern "C" PlayerEntry *FUN_00285230(PlayerEntry *, const PlayerEntry *);
struct PlayerEntry {
    char bytes[0xf4];
    PlayerEntry();
    PlayerEntry &operator=(const PlayerEntry &other)
    {
        FUN_00285230(this, &other);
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
extern char DAT_0034179c[];
extern Adhoc *DAT_00338ac4;
extern ScreenMgr *DAT_003415ac;
TextBank *FUN_0018c9f4(int);
void FUN_00103628(void *, int);
void FUN_0010b6d4(List *, int, int);
void FUN_00114168(ScreenMgr *, int, const char *, int, int);
void FUN_00114178(ScreenMgr *, int, const char *, int);
void FUN_001b1c44(void *, int);
void FUN_00195bb0(void);
void FUN_000baa34(Adhoc *, int);
bool FUN_000bafd0(Adhoc *, const HardwareAddress *, int size, const void *data);
void FUN_0028e5e8(Menu *);
}

static inline const char *Message(int index)
{
    return TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), MENU_TEXT_GROUP, index);
}
static inline void HideSlots(Menu *self)
{
    for (int i = 0; i < (self->singles ? 2 : 4); i++)
        self->slotHidden[i] = 1;
}

/* Switches the wireless match menu to another mode and does what the mode starts with. */
extern "C" void FUN_0028e074(Menu *self, int mode)
{
    List *list;
    self->mode = mode;
    self->timer = 0;
    switch (self->mode) {
    case 0:
        FUN_0010b6d4(self->list, 0, 0);
        list = self->list;
        list->columns = 2;
        list->wrap = 1;
        FUN_00114178(DAT_003415ac, 3, Message(0), 8);
        FUN_0028e5e8(self);
        HideSlots(self);
        break;
    case 1:
        FUN_00103628(DAT_003415ac, 1);
        FUN_00103628(self, 0);
        self->Refresh();
        break;
    case 2:
        self->list->Show(1);
        FUN_001b1c44(DAT_0034179c, 3);
        self->room->info = self->room->info;
        self->room->leaving = 1;
        FUN_00114168(DAT_003415ac, 3, Message(1), 0, 0);
        break;
    case 3:
        FUN_00114168(DAT_003415ac, 2, Message(6), 0, 0);
        FUN_0028e5e8(self);
        HideSlots(self);
        FUN_000baa34(DAT_00338ac4, 5);
        break;
    case 4:
        FUN_00103628(DAT_003415ac, 1);
        self->list->Show(1);
        FUN_00195bb0();
        break;
    case 5:
        FUN_00114168(DAT_003415ac, 0, Message(8), 0, 0);
        if (DAT_00338ac4)
            FUN_000bafd0(DAT_00338ac4, &self->room->info.address, SEQ_INFO_SIZE, self->room->seq);
        break;
    }
}
