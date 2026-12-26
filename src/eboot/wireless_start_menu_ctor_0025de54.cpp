/* HSTMATCH module=EBOOT.BIN start=0x0025de54 end=0x0025e500 symbol=__ct__17WirelessStartMenuFv lang=c++ data=0x002fdabc */
/* Reconstruction by an AI agent from the disassembly (from the near miss of lane big-20261224); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/wireless_start_menu.h"

struct Scene {
    char pad00[0x40];
    void *party;
};

extern "C" {
extern Scene *DAT_003386c8;
extern WirelessStartMenu *DAT_0034a7c4;
extern char *DAT_003415a8;
extern int DAT_003417a4;
void FUN_00104118(WirelessStartMenu *, const char *, int);
Group *FUN_001039d8(WirelessStartMenu *, const char *, int);
Item *FUN_001026b8(Group *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_002535e0(CourtChoice *, int);
int FUN_0025395c(GearChoice *, int);
const char *FUN_00253974(int, int);
void FUN_0010d4a8(UiWidget *);
void FUN_00261670(RoomRow *, Group *, Group *);
void FUN_0025e698(WirelessStartMenu *, int);
}

static inline void SetText(UiWidget *widget, void *text)
{
    widget->unkf8 = text;
    widget->unk138 = 1;
    FUN_0010d4a8(widget);
}

static inline void SetFlag14c(UiWidget *widget, int on)
{
    widget->unk14c = on;
    if (!widget->unk14c)
        FUN_0010d4a8(widget);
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
        index = FUN_002535e0(line->court, index);
    else if (line->kind == 6)
        index = FUN_0025395c(line->gear, index);
    SetText(line->info, (void *)FUN_00253974(line->kind, index));
}

/* Constructor of the wireless start menu: loads the screen layout and looks up its named items and widgets. */
WirelessStartMenu::WirelessStartMenu() : unk5c(DAT_003386c8->party), court(1)
{
    char name[64];

    DAT_0034a7c4 = this;
    FUN_00104118(this, "data/menu/ad_hoc/ad_hoc_01.lay", 0);
    grpTitle = FUN_001039d8(this, "title", 0);
    grpKeyAssign = FUN_001039d8(this, "keyassign", 0);
    grpSelectRoom = FUN_001039d8(this, "selectroom", 0);
    grpMakeRoom = FUN_001039d8(this, "makeroom", 0);
    UiWidget *hand = FUN_001026b8(grpSelectRoom, "yubi_sel0")->widget;
    cursor = hand;
    hand->unkd8 = 2;
    hand->unk114 = 1;
    court.bg = FUN_001026b8(grpMakeRoom, "crbg0")->widget;
    court.type = FUN_001026b8(grpMakeRoom, "crtype0");
    court.typeValue = court.type->unk24;
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i);
        court.paraball[i] = FUN_001026b8(grpMakeRoom, name);
    }
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i + 5);
        court.paraball[i + 5] = FUN_001026b8(grpMakeRoom, name);
    }
    for (int i = 0; i < WIRELESS_LINES; i++) {
        WirelessLine *line = &lines[i + 1];
        line->court = &court;
        line->gear = &gear;
        FUN_000143b0(name, "selectmenu%d", i);
        line->item = FUN_001026b8(grpMakeRoom, name);
        SetFrame(line->item, line->item->unk24 + i);
        FUN_000143b0(name, "selectinfo%d", i);
        line->info = FUN_001026b8(grpMakeRoom, name)->widget;
        ((WidgetView *)line->info)->SetColor(0x80000000);
        line->kind = i + 1;
        line->value = 0;
        ShowValue(line);
        FUN_000143b0(name, "yajirushi_l%d", i);
        line->arrowL = FUN_001026b8(grpMakeRoom, name);
        FUN_000143b0(name, "yajirushi_r%d", i);
        line->arrowR = FUN_001026b8(grpMakeRoom, name);
        FUN_000143b0(name, "nosel%d", i);
        line->noSel = FUN_001026b8(grpMakeRoom, name);
    }
    endBg = FUN_001026b8(grpMakeRoom, "endbg0");
    endBgValue = endBg->unk0;
    endInfo = FUN_001026b8(grpMakeRoom, "endinfo0");
    saveName = FUN_001026b8(grpMakeRoom, "savename0")->widget;
    SetText(saveName, DAT_003415a8 ? DAT_003415a8 + 0x20 : (char *)"GameSharing");
    ((WidgetView *)saveName)->SetColor(0x80000000);
    rangerL0 = FUN_001026b8(grpMakeRoom, "ranger_l0");
    rangerL1 = FUN_001026b8(grpMakeRoom, "ranger_l1");
    rangerR0 = FUN_001026b8(grpMakeRoom, "ranger_r0");
    rangerR1 = FUN_001026b8(grpMakeRoom, "ranger_r1");
    rangerL0Value = rangerL0->value;
    rangerL1Value = rangerL1->value;
    rangerR0Value = rangerR0->value;
    rangerR1Value = rangerR1->value;
    rangerBase = rangerL0->unk24;
    SetFrame(rangerR0, rangerBase + 1);
    SetFrame(rangerR1, rangerBase + 1);
    gear.unk0 = 0;
    gear.info0 = FUN_001026b8(grpMakeRoom, "iromonoinfo0")->widget;
    gear.info1 = FUN_001026b8(grpMakeRoom, "iromonoinfo1")->widget;
    ((WidgetView *)gear.info0)->SetColor(0x80000000);
    ((WidgetView *)gear.info1)->SetColor(0x80000000);
    gear.bg0 = FUN_001026b8(grpMakeRoom, "iromonobg0");
    gear.bg1 = FUN_001026b8(grpMakeRoom, "iromonobg1");
    gear.bgValue = gear.bg0->unk24;
    gear.batsu = FUN_001026b8(grpMakeRoom, "iromonobatsu0");
    gearButton = FUN_001026b8(grpMakeRoom, "iromono_btn0");
    gearAssign = FUN_001026b8(grpMakeRoom, "iromono_assign0");
    title = FUN_001026b8(grpTitle, "title0");
    titleValue = title->unk24;
    unk64 = 0;
    unk65 = 0;
    selText[0] = FUN_001026b8(grpSelectRoom, "sel_text10")->widget;
    selText[1] = FUN_001026b8(grpSelectRoom, "sel_text11")->widget;
    selText[2] = FUN_001026b8(grpSelectRoom, "sel_text20")->widget;
    selText[3] = FUN_001026b8(grpSelectRoom, "sel_text21")->widget;
    selText[4] = FUN_001026b8(grpSelectRoom, "sel_text30")->widget;
    selText[5] = FUN_001026b8(grpSelectRoom, "sel_text31")->widget;
    if (DAT_003417a4 < 9) {
        for (u32 i = 0; i < WIRELESS_SEL_TEXTS; i++)
            SetFlag14c(selText[i], 1);
    }
    FUN_00261670(rooms, grpSelectRoom, grpTitle);
    unk5d0 = 0;
    FUN_0025e698(this, 0);
    Reset();
}
