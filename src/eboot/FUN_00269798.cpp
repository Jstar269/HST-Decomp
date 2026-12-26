/* HSTMATCH module=EBOOT.BIN start=0x00269798 end=0x00269ab0 symbol=__ct__12WirelessMenuFv lang=c++ data=0x002fe05c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/wireless_menu.h"

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

/* What the constructor reads of the player's data. */
struct SaveData {
    char pad0000[0x1414];
    float rate;                 /* 0x1414 */
};

extern "C" {
extern SaveData *DAT_003415a8;
extern int DAT_003417a4;        /* below 9 the rating sits at another place */
void FUN_00104118(WirelessMenu *, const char *, int);
Group *FUN_001039d8(WirelessMenu *, const char *, int);
Item *FUN_001026b8(Group *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_001bc630(float rate);
void FUN_0010d4a8(UiWidget *);
void FUN_00269ab0(WirelessMenu *, int mode);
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

    FUN_00104118(this, "data/menu/ad_hoc/ad_hoc_00.lay", 0);
    grpTitle = FUN_001039d8(this, "title", 0);
    grpMenu = FUN_001039d8(this, "minteni01", 0);
    grpSubMenu = FUN_001039d8(this, "minteni02", 0);
    cursor = FUN_001026b8(grpMenu, "yubi0")->widget;
    for (int i = 0; i < COUNT_OF(item); i++) {
        if (i < 3) {
            FUN_000143b0(name, "menu0%d0", i);
            Item *found = FUN_001026b8(grpMenu, name);
            item[i] = found;
        } else {
            FUN_000143b0(name, "menu0%d0", i - 3);
            Item *found = FUN_001026b8(grpSubMenu, name);
            item[i] = found;
        }
        middleX[i] = MiddleX(item[i]);
        middleY[i] = MiddleY(item[i]);
        size[i] = 1.0f;
    }
    float best = DAT_003415a8 ? DAT_003415a8->rate : 0.01f;
    int step = FUN_001bc630(best);
    rank = FUN_001026b8(grpMenu, "rank0");
    int frame = rank->unk24 + step;
    rankFrame = rank->unk24;
    SetFrame(rank, frame);
    regulation = FUN_001026b8(grpMenu, "regulation0")->widget;
    FUN_000143b0(rate, "(%5.2f)", best);
    SetText(regulation, rate);
    ((WidgetView *)regulation)->SetColor(0x80000000);
    if (DAT_003417a4 < 9)
        MoveTo(regulation, 0, 4);
    rankBg = FUN_001026b8(grpMenu, "rankbg0");
    unk55 = 0;
    for (int i = 0; i < COUNT_OF(selected); i++)
        selected[i] = -1;
    FUN_00269ab0(this, 4);
    Reset();
}
