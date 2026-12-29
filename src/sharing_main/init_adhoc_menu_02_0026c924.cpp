/* HSTMATCH module=hstp_trans_main.prx start=0x0026c924 end=0x0026d050 symbol=__ct__9AdhocMenuFv lang=c++ data=0x003a64b8 */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: signed short loads, and local temp scoping; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with its base class, members and plain arrays; exact match verified; names and types await human review. Data: its string literals (37 strings, 0x003a64b8-0x003a665d) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/adhoc_menu.h"

#define TEXT_COLOR 0x80000000

/* The scene that owns the menu. */
struct Scene {
    char pad00[0x40];
    void *party;                /* 0x40 */
};

extern "C" {
extern Scene *DAT_003e1a08;
extern char *DAT_003ea8e8;
extern char DAT_003a6444[];     /* the layout file */
extern char DAT_003a6464[];
extern char DAT_003a646c[];
extern char DAT_003a6474[];
extern char DAT_003a647c[];
extern char DAT_003a6484[];
extern char DAT_003a6490[];
extern char DAT_003a649c[];
extern char DAT_003a64a8[];
extern char DAT_003a64b4[];
int FUN_000143b0(char *, const char *, ...);
Item *FUN_00108124(Group *, const char *);
Group *FUN_00109304(AdhocMenu *, const char *, int);
void FUN_00109a44(AdhocMenu *, const char *, int);
void FUN_00113a50(UiWidget *);
void FUN_0029134c(ArrowAnim *, Item *, int);
}

static inline void SetText(UiWidget *widget, void *text)
{
    widget->unkf8 = text;
    widget->unk138 = 1;
    FUN_00113a50(widget);
}

static inline void SetFrame(Item *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

/* Loads the layout of the menu, looks up every named item and widget, and prepares the texts, the arrows and the list
   of the members. */
AdhocMenu::AdhocMenu() : unk5c(DAT_003e1a08->party), unk64(0), court(0)
{
    char name[64];

    unk3c8 = 0;
    FUN_00109a44(this, DAT_003a6444, 0);
    grpRoom = FUN_00109304(this, DAT_003a6464, 0);
    grpCourt = FUN_00109304(this, DAT_003a646c, 0);
    grpItems = FUN_00109304(this, DAT_003a6474, 0);
    grpMembers = FUN_00109304(this, DAT_003a647c, 0);
    grpArrows = FUN_00109304(this, DAT_003a6484, 0);
    UiWidget *hand = FUN_00108124(grpCourt, DAT_003a6490)->widget;
    unk58 = hand;
    hand->unkd8 = 2;
    hand->unk114 = 1;
    unk7c = FUN_00108124(grpCourt, DAT_003a649c)->widget;
    SetText(unk7c, DAT_003ea8e8 + 0x20);
    unk7c->SetColor(TEXT_COLOR);
    unk80 = FUN_00108124(grpCourt, DAT_003a64a8)->widget;
    SetText(unk80, DAT_003a64b4);
    court.picture = FUN_00108124(grpCourt, "crbg0")->widget;
    court.type = FUN_00108124(grpCourt, "crtype0");
    court.typeValue = court.type->unk24;
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i);
        court.paraball[i] = FUN_00108124(grpCourt, name);
    }
    for (u32 i = 0; i < 5; i++) {
        FUN_000143b0(name, "crparaball%d", i + 5);
        court.paraball[i + 5] = FUN_00108124(grpCourt, name);
    }
    unk84 = 0;
    sankaNum = FUN_00108124(grpCourt, "sanka_num0");
    sankaNumValue = sankaNum->unk24;
    shiaiType = FUN_00108124(grpCourt, "shiaitype0");
    shiaiTypeValue = shiaiType->unk24;
    sdType = FUN_00108124(grpCourt, "sdtype0");
    sdTypeValue = sdType->unk24;
    shiaiBg = FUN_00108124(grpCourt, "shiaibg0");
    shiaiBgValue = shiaiBg->unk24;
    rangerL0 = FUN_00108124(grpCourt, "ranger_l0");
    rangerL1 = FUN_00108124(grpCourt, "ranger_l1");
    rangerR0 = FUN_00108124(grpCourt, "ranger_r0");
    rangerR1 = FUN_00108124(grpCourt, "ranger_r1");
    rangerL0Value = rangerL0->value;
    rangerL1Value = rangerL1->value;
    rangerR0Value = rangerR0->value;
    rangerR1Value = rangerR1->value;
    rangerBase = rangerL0->unk24;
    SetFrame(rangerR0, rangerBase + 1);
    SetFrame(rangerR1, rangerBase + 1);
    courtName = FUN_00108124(grpCourt, "courtname0")->widget;
    courtName->SetColor(TEXT_COLOR);
    yajirushiL = FUN_00108124(grpArrows, "yajirushi_l0");
    yajirushiR = FUN_00108124(grpArrows, "yajirushi_r0");
    FUN_0029134c(&arrowL, yajirushiL, 1);
    FUN_0029134c(&arrowR, yajirushiR, 0);
    koumoku[0] = FUN_00108124(grpItems, "koumoku0")->widget;
    koumoku[0]->SetColor(TEXT_COLOR);
    koumoku[1] = FUN_00108124(grpItems, "koumoku1")->widget;
    koumoku[1]->SetColor(TEXT_COLOR);
    koumoku[2] = FUN_00108124(grpItems, "koumoku2")->widget;
    koumoku[2]->SetColor(TEXT_COLOR);
    gear.options = 0;
    gear.info[0] = FUN_00108124(grpItems, "iromonoinfo0")->widget;
    gear.info[1] = FUN_00108124(grpItems, "iromonoinfo1")->widget;
    gear.info[0]->SetColor(TEXT_COLOR);
    gear.info[1]->SetColor(TEXT_COLOR);
    gear.bg[0] = FUN_00108124(grpItems, "iromonobg0");
    gear.bg[1] = FUN_00108124(grpItems, "iromonobg1");
    gear.bgValue = gear.bg[0]->unk24;
    for (int i = 0; i < ADHOC_MEMBERS; i++) {
        FUN_000143b0(name, "sankasyaname%d", i);
        UiWidget *text = FUN_00108124(grpMembers, name)->widget;
        memberName[i] = text;
        text->SetColor(TEXT_COLOR);
        FUN_000143b0(name, "rank%d", i);
        Item *item = FUN_00108124(grpMembers, name);
        rank[i] = item;
        rankValue = item->unk24 - 1;
        FUN_000143b0(name, "regulation%d", i);
        text = FUN_00108124(grpMembers, name)->widget;
        regulation[i] = text;
        text->SetColor(TEXT_COLOR);
    }
    roomnum[0] = FUN_00108124(grpRoom, "roomnum10");
    roomnum[1] = FUN_00108124(grpRoom, "roomnum11");
    roomnum[2] = FUN_00108124(grpRoom, "roomnum30");
    roomnum[3] = FUN_00108124(grpRoom, "roomnum31");
    roomnumValue[0] = roomnum[0]->value;
    roomnumValue[1] = roomnum[1]->value;
    roomnumValue[2] = roomnum[2]->value;
    roomnumValue[3] = roomnum[3]->value;
    nodate[0] = FUN_00108124(grpMembers, "nodate0");
    nodate[1] = FUN_00108124(grpMembers, "nodate1");
    nodate[2] = FUN_00108124(grpMembers, "nodate2");
    nodate[3] = FUN_00108124(grpMembers, "nodate3");
    nodate[4] = FUN_00108124(grpMembers, "nodate4");
    nodate[5] = FUN_00108124(grpMembers, "nodate5");
    nodate[6] = FUN_00108124(grpMembers, "nodate6");
    nodate[7] = FUN_00108124(grpMembers, "nodate7");
    titleBg = FUN_00108124(grpRoom, "titlebg0");
    Reset();
}
