/* HSTMATCH module=EBOOT.BIN start=0x0025c474 end=0x0025cba0 symbol=__ct__9AdhocMenuFv lang=c++ data=0x002fd910 */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: signed short loads, and local temp scoping; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with its base class, members and plain arrays; exact match verified; names and types await human review. Data: its string literals (37 strings, 0x002fd910-0x002fdab5) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/adhoc_menu.h"

#define TEXT_COLOR 0x80000000

/* The scene that owns the menu. */
struct Scene {
    char pad00[0x40];
    void *party;                /* 0x40 */
};

extern "C" {
extern Scene *DAT_003386c8;
extern char *DAT_003415a8;
extern char DAT_002fd89c[];     /* the layout file */
extern char DAT_002fd8bc[];
extern char DAT_002fd8c4[];
extern char DAT_002fd8cc[];
extern char DAT_002fd8d4[];
extern char DAT_002fd8dc[];
extern char DAT_002fd8e8[];
extern char DAT_002fd8f4[];
extern char DAT_002fd900[];
extern char DAT_002fd90c[];
int FUN_000143b0(char *, const char *, ...);
Item *FUN_001026b8(Group *, const char *);
Group *FUN_001039d8(AdhocMenu *, const char *, int);
void FUN_00104118(AdhocMenu *, const char *, int);
void FUN_0010d4a8(UiWidget *);
void FUN_0027fed8(ArrowAnim *, Item *, int);
}

static inline void SetText(UiWidget *widget, void *text)
{
    widget->unkf8 = text;
    widget->unk138 = 1;
    FUN_0010d4a8(widget);
}

static inline void SetFrame(Item *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

/* Loads the layout of the menu, looks up every named item and widget, and prepares the texts, the arrows and the list
   of the members. */
AdhocMenu::AdhocMenu() : unk5c(DAT_003386c8->party), unk64(0), court(0)
{
    char name[64];

    unk3c8 = 0;
    FUN_00104118(this, DAT_002fd89c, 0);
    grpRoom = FUN_001039d8(this, DAT_002fd8bc, 0);
    grpCourt = FUN_001039d8(this, DAT_002fd8c4, 0);
    grpItems = FUN_001039d8(this, DAT_002fd8cc, 0);
    grpMembers = FUN_001039d8(this, DAT_002fd8d4, 0);
    grpArrows = FUN_001039d8(this, DAT_002fd8dc, 0);
    UiWidget *hand = FUN_001026b8(grpCourt, DAT_002fd8e8)->widget;
    unk58 = hand;
    hand->unkd8 = 2;
    hand->unk114 = 1;
    unk7c = FUN_001026b8(grpCourt, DAT_002fd8f4)->widget;
    SetText(unk7c, DAT_003415a8 + 0x20);
    unk7c->SetColor(TEXT_COLOR);
    unk80 = FUN_001026b8(grpCourt, DAT_002fd900)->widget;
    SetText(unk80, DAT_002fd90c);
    court.picture = FUN_001026b8(grpCourt, "crbg0")->widget;
    court.type = FUN_001026b8(grpCourt, "crtype0");
    court.typeValue = court.type->unk24;
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i);
        court.paraball[i] = FUN_001026b8(grpCourt, name);
    }
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i + 5);
        court.paraball[i + 5] = FUN_001026b8(grpCourt, name);
    }
    unk84 = 0;
    sankaNum = FUN_001026b8(grpCourt, "sanka_num0");
    sankaNumValue = sankaNum->unk24;
    shiaiType = FUN_001026b8(grpCourt, "shiaitype0");
    shiaiTypeValue = shiaiType->unk24;
    sdType = FUN_001026b8(grpCourt, "sdtype0");
    sdTypeValue = sdType->unk24;
    shiaiBg = FUN_001026b8(grpCourt, "shiaibg0");
    shiaiBgValue = shiaiBg->unk24;
    rangerL0 = FUN_001026b8(grpCourt, "ranger_l0");
    rangerL1 = FUN_001026b8(grpCourt, "ranger_l1");
    rangerR0 = FUN_001026b8(grpCourt, "ranger_r0");
    rangerR1 = FUN_001026b8(grpCourt, "ranger_r1");
    rangerL0Value = rangerL0->value;
    rangerL1Value = rangerL1->value;
    rangerR0Value = rangerR0->value;
    rangerR1Value = rangerR1->value;
    rangerBase = rangerL0->unk24;
    SetFrame(rangerR0, rangerBase + 1);
    SetFrame(rangerR1, rangerBase + 1);
    courtName = FUN_001026b8(grpCourt, "courtname0")->widget;
    courtName->SetColor(TEXT_COLOR);
    yajirushiL = FUN_001026b8(grpArrows, "yajirushi_l0");
    yajirushiR = FUN_001026b8(grpArrows, "yajirushi_r0");
    FUN_0027fed8(&arrowL, yajirushiL, 1);
    FUN_0027fed8(&arrowR, yajirushiR, 0);
    koumoku[0] = FUN_001026b8(grpItems, "koumoku0")->widget;
    koumoku[0]->SetColor(TEXT_COLOR);
    koumoku[1] = FUN_001026b8(grpItems, "koumoku1")->widget;
    koumoku[1]->SetColor(TEXT_COLOR);
    koumoku[2] = FUN_001026b8(grpItems, "koumoku2")->widget;
    koumoku[2]->SetColor(TEXT_COLOR);
    gear.options = 0;
    gear.info[0] = FUN_001026b8(grpItems, "iromonoinfo0")->widget;
    gear.info[1] = FUN_001026b8(grpItems, "iromonoinfo1")->widget;
    gear.info[0]->SetColor(TEXT_COLOR);
    gear.info[1]->SetColor(TEXT_COLOR);
    gear.bg[0] = FUN_001026b8(grpItems, "iromonobg0");
    gear.bg[1] = FUN_001026b8(grpItems, "iromonobg1");
    gear.bgValue = gear.bg[0]->unk24;
    for (int i = 0; i < ADHOC_MEMBERS; i++) {
        FUN_000143b0(name, "sankasyaname%d", i);
        UiWidget *text = FUN_001026b8(grpMembers, name)->widget;
        memberName[i] = text;
        text->SetColor(TEXT_COLOR);
        FUN_000143b0(name, "rank%d", i);
        Item *item = FUN_001026b8(grpMembers, name);
        rank[i] = item;
        rankValue = item->unk24 - 1;
        FUN_000143b0(name, "regulation%d", i);
        text = FUN_001026b8(grpMembers, name)->widget;
        regulation[i] = text;
        text->SetColor(TEXT_COLOR);
    }
    roomnum[0] = FUN_001026b8(grpRoom, "roomnum10");
    roomnum[1] = FUN_001026b8(grpRoom, "roomnum11");
    roomnum[2] = FUN_001026b8(grpRoom, "roomnum30");
    roomnum[3] = FUN_001026b8(grpRoom, "roomnum31");
    roomnumValue[0] = roomnum[0]->value;
    roomnumValue[1] = roomnum[1]->value;
    roomnumValue[2] = roomnum[2]->value;
    roomnumValue[3] = roomnum[3]->value;
    nodate[0] = FUN_001026b8(grpMembers, "nodate0");
    nodate[1] = FUN_001026b8(grpMembers, "nodate1");
    nodate[2] = FUN_001026b8(grpMembers, "nodate2");
    nodate[3] = FUN_001026b8(grpMembers, "nodate3");
    nodate[4] = FUN_001026b8(grpMembers, "nodate4");
    nodate[5] = FUN_001026b8(grpMembers, "nodate5");
    nodate[6] = FUN_001026b8(grpMembers, "nodate6");
    nodate[7] = FUN_001026b8(grpMembers, "nodate7");
    titleBg = FUN_001026b8(grpRoom, "titlebg0");
    Reset();
}
