/* HSTMATCH module=hstp_trans_main.prx start=0x001920bc end=0x001929e8 symbol=FUN_001920bc lang=c++ */
/* Reconstruction by an AI agent: port of item_tab_switch_00185970.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Switches the item select screen to tab `kind` (0 to 3 are item pages, 4 is the summary): tab frames and colours,
   the item page or the result page, the scroll offsets of the lists, the four unread marks and the help line. */
enum { TAB_COUNT = 5, TAB_SUMMARY = 4, MODE_FOUR_SLOTS = 5, ITEM_NONE = 0x7fffffff };

struct Icon {
    char pad00[0x24];
    int frame;              /* 0x24 */
    int baseFrame;          /* 0x28 */
    void SetFrames(int value)
    {
        frame = value;
        baseFrame = value;
    }
};

struct IconItem {
    Icon *icon;
    int frame;              /* 0x04 */
    char pad08[0xc];
};

struct ListWidget {
    virtual void slot0();
    virtual void Hide(int hidden);
    char pad004[0xd8 - 4];
    int rowHeight;          /* 0xd8 */
    char pad0dc[0xec - 0xdc];
    int offsetY;            /* 0xec */
};

struct ScrollBar {
    char pad000[0xd8];
    int total;              /* 0xd8 */
    int visible;            /* 0xdc */
    float position;         /* 0xe0 */
    void SetRange(int newTotal, int newVisible)
    {
        total = newTotal;
        visible = newVisible;
    }
};

struct ColorTable {
    char pad00[0xa8];
    int red;                /* 0xa8 */
    int green;              /* 0xac */
    int blue;               /* 0xb0 */
};

template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    T &operator[](unsigned i) { return data[i]; }
};

struct Game {
    char pad000[0x5bc];
    int mode;               /* 0x5bc */
    Vector<int> selected;   /* 0x5c0 */
};

struct HelpLine;

struct ItemView {
    char pad0000[4];
    HelpLine *help;         /* 0x0004 */
    char pad0008[0x1f50 - 8];
    ListWidget *panels[3];  /* 0x1f50 */
    char pad1f5c[0x1f74 - 0x1f5c];
    IconItem items[64];     /* 0x1f74 */
    char pad2474[0x280c - 0x2474];
    IconItem marks[4];      /* 0x280c */
    ListWidget *tabs;       /* 0x285c */
    ScrollBar *bar;         /* 0x2860 */
    char pad2864[0x2878 - 0x2864];
    ListWidget *frameList;  /* 0x2878 */
    int unk287c;
    ListWidget *markList;   /* 0x2880 */
    int unk2884;
    ListWidget *racketList; /* 0x2888 */
    char pad288c[0x2894 - 0x288c];
    ListWidget *shoeList;   /* 0x2894 */
    char pad2898[0x28a0 - 0x2898];
    ListWidget *wearList;   /* 0x28a0 */
    int unk28a4;
    ListWidget *lockList;   /* 0x28a8 */
    char pad28ac[0x2a2c - 0x28ac];
    unsigned char unread[4]; /* 0x2a2c */
};

extern "C" {
Game *FUN_00177e98(void);
ColorTable *FUN_00177eb4(void);
void FUN_00105470(Icon *icon, int hidden);
void FUN_001055a4(Icon *icon, unsigned color);
void FUN_001118ac(ListWidget *list, int first, int last);
void FUN_00111b58(ListWidget *list, int index, int animate);
void FUN_0011988c(HelpLine *help, const char *text, int force);
void FUN_00191248(ItemView *self, unsigned *frameColor, unsigned *itemColor, int kind);
unsigned FUN_00191524(ItemView *self, int kind);
void FUN_0019192c(ItemView *self, int kind, int first, int last, int page, int cursor, bool keep, unsigned color, int index);
void FUN_00192ce8(ItemView *self, int kind, bool keep);
void FUN_00193178(ItemView *self, int kind, int page, int cursor);
void FUN_001934b0(ItemView *self, int first, int last, int page);
void FUN_001939ec(ItemView *self);
const char *FUN_0020d1e0(int group, int table, int index);
int FUN_00225dec(int value);
}

static inline unsigned PackColor(const ColorTable *colors)
{
    unsigned short red = FUN_00225dec(colors->red);
    unsigned short green = FUN_00225dec(colors->green);
    int blue = FUN_00225dec(colors->blue);
    return (red & 0xff) | ((((blue & 0xff) << 16) | 0x80000000) | ((green & 0xff) << 8));
}

extern "C" void FUN_001920bc(ItemView *self, int kind, int first, int last, int page, int cursor, int total, bool keep, int index)
{
    unsigned frameColor = 0;
    unsigned itemColor = 0;
    FUN_00191248(self, &frameColor, &itemColor, kind);
    IconItem *title = &self->items[0];
    switch (FUN_00177e98()->selected[kind]) {
    case 0:
        title->icon->SetFrames(title->frame + 1);
        break;
    case 1:
        title->icon->SetFrames(title->frame + 2);
        break;
    case 2:
        if (FUN_00177e98()->mode == MODE_FOUR_SLOTS)
            title->icon->SetFrames(title->frame + 3);
        else
            title->icon->SetFrames(title->frame + 5);
        break;
    case 3:
        title->icon->SetFrames(title->frame + 4);
        break;
    case 4:
        title->icon->SetFrames(title->frame + 6);
        break;
    }
    FUN_001939ec(self);
    switch (kind) {
    case TAB_SUMMARY:
        self->panels[0]->Hide(0);
        self->panels[1]->Hide(1);
        self->panels[2]->Hide(1);
        FUN_00105470(self->items[58].icon, 0);
        FUN_00105470(self->items[59].icon, 0);
        FUN_00105470(self->items[60].icon, 0);
        FUN_00105470(self->items[47].icon, 0);
        FUN_00105470(self->items[48].icon, 0);
        self->lockList->Hide(1);
        self->frameList->Hide(1);
        self->markList->Hide(1);
        self->racketList->Hide(1);
        self->shoeList->Hide(1);
        self->wearList->Hide(1);
        if (keep) {
            FUN_00111b58(self->tabs, kind, 0);
        } else {
            FUN_001118ac(self->tabs, 0, 0);
            FUN_00111b58(self->tabs, 0, 0);
        }
        FUN_00192ce8(self, kind, keep);
        break;
    default: {
        self->panels[0]->Hide(1);
        self->panels[1]->Hide(0);
        self->panels[2]->Hide(0);
        FUN_00105470(self->items[58].icon, 0);
        self->tabs->Hide(0);
        for (int i = 10; i <= 45; i++)
            FUN_00105470(self->items[i].icon, 1);
        FUN_0019192c(self, kind, first, last, page, cursor, keep, itemColor, index);
        if (keep) {
            FUN_00111b58(self->tabs, kind, 0);
        } else {
            FUN_001118ac(self->tabs, 1, 12);
            FUN_001934b0(self, first, last, page);
        }
        FUN_001055a4(self->items[63].icon, frameColor);
        self->frameList->offsetY = -page * self->frameList->rowHeight;
        self->markList->offsetY = -page * self->frameList->rowHeight;
        self->lockList->offsetY = -page * self->frameList->rowHeight;
        switch (kind) {
        case 0:
            self->racketList->offsetY = -page * self->racketList->rowHeight;
            break;
        case 1:
            self->shoeList->offsetY = -page * self->shoeList->rowHeight;
            break;
        case 2:
        case 3:
            self->wearList->offsetY = -page * self->wearList->rowHeight;
            break;
        }
        self->bar->SetRange(total, 3);
        self->bar->position = page;
        IconItem *heading = &self->items[61];
        switch (kind) {
        case 2:
            if (FUN_00177e98()->mode == MODE_FOUR_SLOTS)
                heading->icon->SetFrames(heading->frame + kind);
            else
                heading->icon->SetFrames(heading->frame + 4);
            break;
        default:
            heading->icon->SetFrames(heading->frame + kind);
            break;
        }
        break;
    }
    }
    {
        IconItem *a = &self->items[58];
        IconItem *b = &self->items[59];
        IconItem *c = &self->items[60];
        if (FUN_00177e98()->mode == MODE_FOUR_SLOTS) {
            FUN_00105470(a->icon, 0);
            FUN_00105470(b->icon, 0);
            FUN_00105470(c->icon, 0);
            b->icon->SetFrames(b->frame + 1);
            c->icon->SetFrames(c->frame + 2);
        } else {
            FUN_00105470(a->icon, 0);
            FUN_00105470(b->icon, 1);
            FUN_00105470(c->icon, 0);
            b->icon->SetFrames(b->frame + 1);
            c->icon->SetFrames(c->frame + 2);
        }
    }
    for (int i = 0; i < TAB_COUNT; i++) {
        IconItem *glow = &self->items[49 + i];
        IconItem *tab = &self->items[53 + i];
        int item = FUN_00177e98()->selected[i];
        if (i == TAB_SUMMARY)
            glow = 0;
        if (item == ITEM_NONE) {
            if (glow != 0)
                FUN_00105470(glow->icon, 1);
            FUN_00105470(tab->icon, 1);
        } else {
            FUN_00105470(tab->icon, 0);
            if (kind == i) {
                if (glow != 0)
                    FUN_00105470(glow->icon, 0);
                FUN_001055a4(tab->icon, PackColor(FUN_00177eb4()));
            } else {
                if (glow != 0)
                    FUN_00105470(glow->icon, 1);
                FUN_001055a4(tab->icon, FUN_00191524(self, i));
            }
            if (glow != 0)
                FUN_001055a4(glow->icon, frameColor);
        }
    }
    for (int i = 0; i < 4; i++) {
        IconItem *mark = &self->marks[i];
        if (i == 3) {
            if (FUN_00177e98()->mode == MODE_FOUR_SLOTS && self->unread[i])
                FUN_00105470(mark->icon, 0);
            else
                FUN_00105470(mark->icon, 1);
        } else {
            if (self->unread[i])
                FUN_00105470(mark->icon, 0);
            else
                FUN_00105470(mark->icon, 1);
        }
    }
    FUN_00193178(self, kind, page, cursor);
    if (self->help != 0) {
        switch (kind) {
        case 0:
            FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 0), 0);
            break;
        case 1:
            FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 1), 0);
            break;
        case 2:
            if (FUN_00177e98()->mode == MODE_FOUR_SLOTS)
                FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 2), 0);
            else
                FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 4), 0);
            break;
        case 3:
            FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 3), 0);
            break;
        case 4:
            if (keep)
                FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 5), 0);
            else
                FUN_0011988c(self->help, FUN_0020d1e0(18, 27, 6), 0);
            break;
        }
    }
}
