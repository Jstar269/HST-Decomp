/* HSTMATCH module=hstp_trans_main.prx start=0x0027a714 end=0x0027aa2c symbol=__ct__12WirelessMenuFv lang=c++ data=0x003a6cf8 */
/* Reconstruction by an AI agent: port of FUN_00269798.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define MENU_PAGE B_0010873c
#define CURSOR_PAGE M_003b264c
#include "hst/wireless_menu.h"

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

/* What the constructor reads of the player's data. */
struct SaveData {
    char pad0000[0x1414];
    float rate;                 /* 0x1414 */
};

extern "C" {
extern SaveData *DAT_003ea8e8;
extern int DAT_003eaae0;        /* below 9 the rating sits at another place */
void FUN_00109a44(WirelessMenu *, const char *, int);
Group *FUN_00109304(WirelessMenu *, const char *, int);
Item *FUN_00108124(Group *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_001ca418(float rate);
void FUN_00113a50(UiWidget *);
void FUN_0027aa2c(WirelessMenu *, int mode);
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

static inline void MoveTo(UiWidget *widget, short x, short y)
{
    short dx = x - widget->left;
    widget->left = x;
    widget->right += dx;
    short dy = y - widget->top;
    widget->top = y;
    widget->bottom += dy;
}

static inline short MiddleX(const Item *it) { return (it->value + it->right) / 2; }
static inline short MiddleY(const Item *it) { return (it->top + it->bottom) / 2; }

/* Loads the layout, looks up its items and shows the player's rank and rating. */
WirelessMenu::WirelessMenu()
{
    char name[64];

    FUN_00109a44(this, "data/menu/ad_hoc/ad_hoc_00.lay", 0);
    grpTitle = FUN_00109304(this, "title", 0);
    grpMenu = FUN_00109304(this, "minteni01", 0);
    grpSubMenu = FUN_00109304(this, "minteni02", 0);
    cursor = FUN_00108124(grpMenu, "yubi0")->widget;
    for (int i = 0; i < COUNT_OF(item); i++) {
        if (i < 3) {
            FUN_000143b0(name, "menu0%d0", i);
            Item *found = FUN_00108124(grpMenu, name);
            item[i] = found;
        } else {
            FUN_000143b0(name, "menu0%d0", i - 3);
            Item *found = FUN_00108124(grpSubMenu, name);
            item[i] = found;
        }
        middleX[i] = MiddleX(item[i]);
        middleY[i] = MiddleY(item[i]);
        size[i] = 1.0f;
    }
    float best = DAT_003ea8e8 ? DAT_003ea8e8->rate : 0.01f;
    int step = FUN_001ca418(best);
    rank = FUN_00108124(grpMenu, "rank0");
    int frame = rank->unk24 + step;
    rankFrame = rank->unk24;
    SetFrame(rank, frame);
    regulation = FUN_00108124(grpMenu, "regulation0")->widget;
    FUN_000143b0(rate, "(%5.2f)", best);
    SetText(regulation, rate);
    ((WidgetView *)regulation)->SetColor(0x80000000);
    if (DAT_003eaae0 < 9)
        MoveTo(regulation, 0, 4);
    rankBg = FUN_00108124(grpMenu, "rankbg0");
    unk55 = 0;
    for (int i = 0; i < COUNT_OF(selected); i++)
        selected[i] = -1;
    FUN_0027aa2c(this, 4);
    Reset();
}
