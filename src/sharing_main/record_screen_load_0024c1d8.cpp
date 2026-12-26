/* HSTMATCH module=hstp_trans_main.prx start=0x0024c1d8 end=0x0024c444 symbol=FUN_0024c1d8 lang=c++ data=0x0039de00 */
/* Reconstruction by an AI agent: port of record_screen_load_0023c040.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/record_screen.h"

struct Loader;
struct Party;
struct Lobby;

/* A named sprite of the layout: group, then name. */
struct ItemName {
    unsigned char group;
    char name[32];
};

struct NameTable {
    ItemName *names;
};

extern "C" {
extern Loader DAT_003b7ebc;
extern NameTable DAT_003f39f0;
extern Party *DAT_003e1a08;
extern Lobby *DAT_003f344c;
extern const char *DAT_0039dddc[];       /* names of the groups */
extern ItemName DAT_002da55c[], DAT_002da72c[], DAT_002da9e4[], DAT_002daa08[], DAT_002daa2c[];
bool FUN_0001c684(Loader *, int, const char *, ...);
void FUN_0001c73c(Loader *);
int FUN_002262f8(NameTable *, const char *path, int count);
void FUN_00109a44(MenuPage *, const char *path, int);
void FUN_00108e6c(void *, float);
void FUN_001090f4(MenuPage *, int);
void FUN_00108f54(MenuPage *, int);
MenuHelp *FUN_0008f170(Party *);
MenuHelp *FUN_001dbee0(Lobby *);
void FUN_00225e94(RecordGroup **, MenuPage *, const char **names, int count);
void FUN_00225f18(RecordItem *, RecordGroup **, ItemName *, int count);
void FUN_00225fb4(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_002260f0(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_00226050(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_0022618c(RecordTabs **, RecordGroup **, ItemName *);
void FUN_00226298(void **, RecordGroup **, ItemName *);
}

/* Loads the layout of the player record screen and looks up its groups, sprites, texts and numbers. */
extern "C" int FUN_0024c1d8(RecordScreen *self)
{
    FUN_0001c684(&DAT_003b7ebc, 1, "menu/status_02.xb");
    FUN_002262f8(&DAT_003f39f0, "data/menu/status/status_unitlist.txt", RECORD_ITEMS);
    FUN_00109a44(self->page, "data/menu/status/status.lay", 0);
    FUN_00108e6c(self->page, 2000.0f);
    FUN_001090f4(self->page, 16);
    FUN_0001c73c(&DAT_003b7ebc);
    if (DAT_003e1a08)
        self->help = FUN_0008f170(DAT_003e1a08);
    else if (DAT_003f344c)
        self->help = FUN_001dbee0(DAT_003f344c);
    if (self->help)
        FUN_00108e6c(self->help, 2300.0f);
    FUN_00225e94(self->group, self->page, DAT_0039dddc, RECORD_GROUPS);
    FUN_00225f18(self->item, self->group, DAT_003f39f0.names, RECORD_ITEMS);
    FUN_00225fb4(self->text, self->group, DAT_002da55c, RECORD_TEXTS);
    FUN_002260f0(self->number, self->group, DAT_002da72c, RECORD_NUMBERS);
    FUN_00226050(&self->calendar, self->group, DAT_002da9e4, 1);
    FUN_0022618c(&self->tabs, self->group, DAT_002daa08);
    FUN_00226298(&self->bar, self->group, DAT_002daa2c);
    self->tabs->Rewind();
    self->tabs->SetDepth(2300.0f);
    self->tabs->SetOrder(-256);
    RecordSprite *help = self->item[184].sprite;
    self->group[6]->SetArea(0, help->x0, help->y0, help->x1, help->y1);
    RecordGroup *box = self->group[6];
    RecordSprite *grid = self->item[174].sprite;
    self->grid->Set((int)box->x, (int)box->y, grid->Width(), grid->Height());
    self->gaugeWidth = self->item[126].sprite->Width();
    FUN_00108f54(self->page, 0);
    return 1;
}
