/* HSTMATCH module=EBOOT.BIN start=0x0023c040 end=0x0023c2ac symbol=FUN_0023c040 lang=c++ data=0x002f548c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Loader DAT_0030ebf4;
extern NameTable DAT_0034a6c0;
extern Party *DAT_003386c8;
extern Lobby *DAT_0034a114;
extern const char *DAT_002f5468[];       /* names of the groups */
extern ItemName DAT_002c9f9c[], DAT_002ca16c[], DAT_002ca424[], DAT_002ca448[], DAT_002ca46c[];
bool FUN_0001cad0(Loader *, int, const char *, ...);
void FUN_0001cb88(Loader *);
int FUN_002172f4(NameTable *, const char *path, int count);
void FUN_00104118(MenuPage *, const char *path, int);
void FUN_00103540(void *, float);
void FUN_001037c8(MenuPage *, int);
void FUN_00103628(MenuPage *, int);
MenuHelp *FUN_0008d994(Party *);
MenuHelp *FUN_001cd804(Lobby *);
void FUN_00216e90(RecordGroup **, MenuPage *, const char **names, int count);
void FUN_00216f14(RecordItem *, RecordGroup **, ItemName *, int count);
void FUN_00216fb0(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_002170ec(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_0021704c(RecordLabel *, RecordGroup **, ItemName *, int count);
void FUN_00217188(RecordTabs **, RecordGroup **, ItemName *);
void FUN_00217294(void **, RecordGroup **, ItemName *);
}

/* Loads the layout of the player record screen and looks up its groups, sprites, texts and numbers. */
extern "C" int FUN_0023c040(RecordScreen *self)
{
    FUN_0001cad0(&DAT_0030ebf4, 1, "menu/status_02.xb");
    FUN_002172f4(&DAT_0034a6c0, "data/menu/status/status_unitlist.txt", RECORD_ITEMS);
    FUN_00104118(self->page, "data/menu/status/status.lay", 0);
    FUN_00103540(self->page, 2000.0f);
    FUN_001037c8(self->page, 16);
    FUN_0001cb88(&DAT_0030ebf4);
    if (DAT_003386c8)
        self->help = FUN_0008d994(DAT_003386c8);
    else if (DAT_0034a114)
        self->help = FUN_001cd804(DAT_0034a114);
    if (self->help)
        FUN_00103540(self->help, 2300.0f);
    FUN_00216e90(self->group, self->page, DAT_002f5468, RECORD_GROUPS);
    FUN_00216f14(self->item, self->group, DAT_0034a6c0.names, RECORD_ITEMS);
    FUN_00216fb0(self->text, self->group, DAT_002c9f9c, RECORD_TEXTS);
    FUN_002170ec(self->number, self->group, DAT_002ca16c, RECORD_NUMBERS);
    FUN_0021704c(&self->calendar, self->group, DAT_002ca424, 1);
    FUN_00217188(&self->tabs, self->group, DAT_002ca448);
    FUN_00217294(&self->bar, self->group, DAT_002ca46c);
    self->tabs->Rewind();
    self->tabs->SetDepth(2300.0f);
    self->tabs->SetOrder(-256);
    RecordSprite *help = self->item[184].sprite;
    self->group[6]->SetArea(0, help->x0, help->y0, help->x1, help->y1);
    RecordGroup *box = self->group[6];
    RecordSprite *grid = self->item[174].sprite;
    self->grid->Set((int)box->x, (int)box->y, grid->Width(), grid->Height());
    self->gaugeWidth = self->item[126].sprite->Width();
    FUN_00103628(self->page, 0);
    return 1;
}
