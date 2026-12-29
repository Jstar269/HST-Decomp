/* HSTMATCH module=hstp_trans_main.prx start=0x0018f1bc end=0x0018f598 symbol=FUN_0018f1bc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the numbered icons, the skill labels and the gauges are the arrays that ability_panel_update_001826b8.cpp fills, in place of byte offsets, and the gauges hold floats; exact match verified; names and types await human review. */
/* Updates the panel of a character on the select screen for the item the cursor is on: the marks of a free place, the
   abilities, or empty gauges when the item cannot be chosen, and the two digits of the number of the page. */
enum {
    ABILITY_COUNT = 5, SKILL_COUNT = 4,
    ITEM_TENS = 172, ITEM_ONES = 173, ITEM_PLAIN = 174, ITEM_OUTFIT = 179, ITEM_SKILL = 206,
    ID_NONE = 0x7fff, ID_RANDOM = 0x7ffe
};

struct Icon {
    char pad00[0x24];
    int frame;              /* 0x24 */
    int shownFrame;         /* 0x28 */
    void SetFrame(int n)
    {
        frame = n;
        shownFrame = n;
    }
};

extern "C" void FUN_00105470(Icon *icon, int hidden);

struct IconItem {
    Icon *icon;             /* 0x00 */
    int baseFrame;          /* 0x04 */
    char pad08[0x14 - 8];
};

struct Widget {
    virtual void slot0();
    virtual void Hide(int hidden);
};

struct Label {
    Icon *icon;
    Widget *text;
    int color;
};

struct Gauge {
    float value;
    int shown;
};

struct SelectView {
    char pad0000[0x34];
    Widget *mark0;          /* 0x0034 */
    Widget *mark1;          /* 0x0038 */
    char pad003c[0x44 - 0x3c];
    IconItem items[215];    /* 0x0044 */
    char pad1110[0x1150 - 0x1110];
    Label skills[SKILL_COUNT]; /* 0x1150 */
    char pad1180[0x118c - 0x1180];
    Gauge gauges[4][ABILITY_COUNT]; /* 0x118c plain, gain, full, current */
};

struct ListItem {
    char pad00[8];
    unsigned char locked;   /* 0x08 */
    unsigned char noNumber; /* 0x09 */
    unsigned char unk0a;
    unsigned char selected; /* 0x0b */
    unsigned char hidden;   /* 0x0c */
    bool IsFree() const
    {
        if (locked != 0 || selected != 0 || hidden != 0)
            return false;
        return true;
    }
};

struct ListRow {
    ListItem **items;
    int size;
    int capacity;
};

struct List {
    int unk00;
    int column;             /* 0x04 */
    int row;                /* 0x08 */
    char pad0c[0x18 - 0xc];
    ListRow *rows;          /* 0x18 */
};

struct Game {
    char pad000[0x8c];
    int form;               /* 0x08c */
    char pad090[0x3e8 - 0x90];
    void (*GetAbility)(int id); /* 0x3e8 */
    unsigned short *(*GetOutfit)(int id, int costume); /* 0x3ec */
    char pad3f0[0x538 - 0x3f0];
    List *list;             /* 0x538 */
    char pad53c[0x548 - 0x53c];
    int (*GetExtra)(int id); /* 0x548 */
    char pad54c[4];
    int (*GetCostume)(int id); /* 0x550 */
};

extern "C" {
Game *FUN_00177e98();
void FUN_0018edac(SelectView *, int id, unsigned short costume, unsigned short face, unsigned short racket,
                  unsigned short extra, int withParts);
}

static inline int GetExtra(int id)
{
    Game *game = FUN_00177e98();
    if (id != ID_NONE && id != ID_RANDOM)
        return game->GetExtra(id);
    return 0;
}

static inline int GetCostume(int id)
{
    Game *game = FUN_00177e98();
    if (id != ID_NONE && id != ID_RANDOM)
        return game->GetCostume(id);
    return 0;
}

extern "C" void FUN_0018f1bc(SelectView *self, int id)
{
    List *list = FUN_00177e98()->list;
    ListItem *item = list->rows[list->row].items[list->column];
    if (id == ID_RANDOM || id == ID_NONE) {
        self->mark0->Hide(1);
        self->mark1->Hide(1);
    } else if (!item->IsFree()) {
        self->mark0->Hide(0);
        self->mark1->Hide(0);
        for (int i = 0; i < ABILITY_COUNT; i++) {
            IconItem *plain = &self->items[i + ITEM_PLAIN];
            IconItem *outfit = &self->items[i + ITEM_OUTFIT];
            self->gauges[0][i].value = 0.0f;
            self->gauges[1][i].value = 0.0f;
            self->gauges[2][i].value = 0.0f;
            self->gauges[3][i].value = 0.0f;
            plain->icon->SetFrame(plain->baseFrame + 6);
            outfit->icon->SetFrame(outfit->baseFrame + 6);
        }
        for (int i = 0; i < SKILL_COUNT; i++) {
            self->skills[i].text->Hide(1);
            FUN_00105470(self->items[i + ITEM_SKILL].icon, 1);
        }
    } else {
        FUN_00177e98()->GetAbility(id);
        int extra = GetExtra(id);
        int costume = GetCostume(id);
        unsigned short *outfit = FUN_00177e98()->GetOutfit(id, costume);
        self->mark0->Hide(0);
        self->mark1->Hide(0);
        FUN_0018edac(self, id, outfit[0], outfit[1], outfit[2], outfit[3], extra);
    }

    IconItem *tens = &self->items[ITEM_TENS];
    IconItem *ones = &self->items[ITEM_ONES];
    int number = FUN_00177e98()->form + 1;
    int high = number / 10;
    int low = number % 10;
    if (item->noNumber) {
        FUN_00105470(tens->icon, 1);
        FUN_00105470(ones->icon, 1);
    } else if (!item->IsFree()) {
        FUN_00105470(tens->icon, 0);
        tens->icon->frame = tens->icon->shownFrame + 10;
        FUN_00105470(ones->icon, 0);
        ones->icon->frame = ones->icon->shownFrame + 11;
    } else if (high != 0) {
        FUN_00105470(tens->icon, 0);
        tens->icon->frame = tens->icon->shownFrame + high;
        FUN_00105470(ones->icon, 0);
        ones->icon->frame = ones->icon->shownFrame + low;
    } else {
        FUN_00105470(tens->icon, 0);
        tens->icon->frame = tens->icon->shownFrame + low;
        FUN_00105470(ones->icon, 1);
    }
}
