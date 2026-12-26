/* HSTMATCH module=hstp_trans_main.prx start=0x0026ec7c end=0x0026f328 symbol=__ct__17WirelessStartMenuFv lang=c++ data=0x003a66cc */
/* Reconstruction by an AI agent: port of wireless_start_menu_ctor_0025de54.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define MENU_PAGE B_0010873c
#define CURSOR_PAGE M_003b264c
#include "hst/types.h"
#include "hst/wireless_start_menu.h"

struct Scene {
    char pad00[0x40];
    void *party;
};

extern "C" {
extern Scene *DAT_003e1a08;
extern WirelessStartMenu *DAT_003f3af4;
extern char *DAT_003ea8e8;
extern int DAT_003eaae0;
void FUN_00109a44(WirelessStartMenu *, const char *, int);
Group *FUN_00109304(WirelessStartMenu *, const char *, int);
Item *FUN_00108124(Group *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_00263998(CourtChoice *, int);
int FUN_00263d94(GearChoice *, int);
const char *FUN_00263df4(int, int);
void FUN_00113a50(UiWidget *);
void FUN_00272498(RoomRow *, Group *, Group *);
void FUN_0026f4c0(WirelessStartMenu *, int);
}

static inline void SetText(UiWidget *widget, void *text)
{
    widget->unkf8 = text;
    widget->unk138 = 1;
    FUN_00113a50(widget);
}

static inline void SetFlag14c(UiWidget *widget, int on)
{
    widget->unk14c = on;
    if (!widget->unk14c)
        FUN_00113a50(widget);
}

static inline void SetFrame(Item *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

/* Shows the text of a line's value. */
static inline void ShowValue(WirelessLine *line)
{
    int index = line->value;
    if (line->kind == 2)
        index = FUN_00263998(line->court, index);
    else if (line->kind == 6)
        index = FUN_00263d94(line->gear, index);
    SetText(line->info, (void *)FUN_00263df4(line->kind, index));
}

/* Constructor of the wireless start menu: loads the screen layout and looks up its named items and widgets. */
WirelessStartMenu::WirelessStartMenu() : unk5c(DAT_003e1a08->party), court(1)
{
    char name[64];

    DAT_003f3af4 = this;
    FUN_00109a44(this, "data/menu/ad_hoc/ad_hoc_01.lay", 0);
    grpTitle = FUN_00109304(this, "title", 0);
    grpKeyAssign = FUN_00109304(this, "keyassign", 0);
    grpSelectRoom = FUN_00109304(this, "selectroom", 0);
    grpMakeRoom = FUN_00109304(this, "makeroom", 0);
    UiWidget *hand = FUN_00108124(grpSelectRoom, "yubi_sel0")->widget;
    cursor = hand;
    hand->unkd8 = 2;
    hand->unk114 = 1;
    court.bg = FUN_00108124(grpMakeRoom, "crbg0")->widget;
    court.type = FUN_00108124(grpMakeRoom, "crtype0");
    court.typeValue = court.type->unk24;
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i);
        court.paraball[i] = FUN_00108124(grpMakeRoom, name);
    }
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i + 5);
        court.paraball[i + 5] = FUN_00108124(grpMakeRoom, name);
    }
    for (int i = 0; i < WIRELESS_LINES; i++) {
        WirelessLine *line = &lines[i + 1];
        line->court = &court;
        line->gear = &gear;
        FUN_000143b0(name, "selectmenu%d", i);
        line->item = FUN_00108124(grpMakeRoom, name);
        SetFrame(line->item, line->item->unk24 + i);
        FUN_000143b0(name, "selectinfo%d", i);
        line->info = FUN_00108124(grpMakeRoom, name)->widget;
        ((WidgetView *)line->info)->SetColor(0x80000000);
        line->kind = i + 1;
        line->value = 0;
        ShowValue(line);
        FUN_000143b0(name, "yajirushi_l%d", i);
        line->arrowL = FUN_00108124(grpMakeRoom, name);
        FUN_000143b0(name, "yajirushi_r%d", i);
        line->arrowR = FUN_00108124(grpMakeRoom, name);
        FUN_000143b0(name, "nosel%d", i);
        line->noSel = FUN_00108124(grpMakeRoom, name);
    }
    endBg = FUN_00108124(grpMakeRoom, "endbg0");
    endBgValue = endBg->unk0;
    endInfo = FUN_00108124(grpMakeRoom, "endinfo0");
    saveName = FUN_00108124(grpMakeRoom, "savename0")->widget;
    SetText(saveName, DAT_003ea8e8 ? DAT_003ea8e8 + 0x20 : (char *)"GameSharing");
    ((WidgetView *)saveName)->SetColor(0x80000000);
    rangerL0 = FUN_00108124(grpMakeRoom, "ranger_l0");
    rangerL1 = FUN_00108124(grpMakeRoom, "ranger_l1");
    rangerR0 = FUN_00108124(grpMakeRoom, "ranger_r0");
    rangerR1 = FUN_00108124(grpMakeRoom, "ranger_r1");
    rangerL0Value = rangerL0->value;
    rangerL1Value = rangerL1->value;
    rangerR0Value = rangerR0->value;
    rangerR1Value = rangerR1->value;
    rangerBase = rangerL0->unk24;
    SetFrame(rangerR0, rangerBase + 1);
    SetFrame(rangerR1, rangerBase + 1);
    gear.unk0 = 0;
    gear.info0 = FUN_00108124(grpMakeRoom, "iromonoinfo0")->widget;
    gear.info1 = FUN_00108124(grpMakeRoom, "iromonoinfo1")->widget;
    ((WidgetView *)gear.info0)->SetColor(0x80000000);
    ((WidgetView *)gear.info1)->SetColor(0x80000000);
    gear.bg0 = FUN_00108124(grpMakeRoom, "iromonobg0");
    gear.bg1 = FUN_00108124(grpMakeRoom, "iromonobg1");
    gear.bgValue = gear.bg0->unk24;
    gear.batsu = FUN_00108124(grpMakeRoom, "iromonobatsu0");
    gearButton = FUN_00108124(grpMakeRoom, "iromono_btn0");
    gearAssign = FUN_00108124(grpMakeRoom, "iromono_assign0");
    title = FUN_00108124(grpTitle, "title0");
    titleValue = title->unk24;
    unk64 = 0;
    unk65 = 0;
    selText[0] = FUN_00108124(grpSelectRoom, "sel_text10")->widget;
    selText[1] = FUN_00108124(grpSelectRoom, "sel_text11")->widget;
    selText[2] = FUN_00108124(grpSelectRoom, "sel_text20")->widget;
    selText[3] = FUN_00108124(grpSelectRoom, "sel_text21")->widget;
    selText[4] = FUN_00108124(grpSelectRoom, "sel_text30")->widget;
    selText[5] = FUN_00108124(grpSelectRoom, "sel_text31")->widget;
    if (DAT_003eaae0 < 9) {
        for (u32 i = 0; i < WIRELESS_SEL_TEXTS; i++)
            SetFlag14c(selText[i], 1);
    }
    FUN_00272498(rooms, grpSelectRoom, grpTitle);
    unk5d0 = 0;
    FUN_0026f4c0(this, 0);
    Reset();
}
