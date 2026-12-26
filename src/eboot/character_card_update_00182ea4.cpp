/* HSTMATCH module=EBOOT.BIN start=0x00182ea4 end=0x001833f4 symbol=FUN_00182ea4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Refreshes the character card of the select screen for character `id`: portrait frame, name, handedness icons,
   new/known caption and level. A locked entry shows blanks, the two "no character" ids hide the card. */
struct ColorWords {
    int red, green, blue;
};

struct ColorTable {
    char pad00[0xb4];
    ColorWords left;        /* 0xb4 */
    ColorWords both;        /* 0xc0 */
};

struct Icon {
    char pad00[0x24];
    int frame;              /* 0x24 */
    int baseFrame;          /* 0x28 */
};

struct IconItem {
    Icon *icon;
    char pad04[0x10];
};

struct Widget {
    virtual void slot0();
    virtual void Hide(int hidden);
};

struct TextWidget;
extern "C" void FUN_0010d4a8(TextWidget *text);

struct TextWidget {
    virtual void slot0();
    virtual void Hide(int hidden);
    virtual void slot2();
    virtual void slot3();
    virtual void SetColor(int color);
    char pad004[0xf8 - 4];
    const char *str;        /* 0xf8 */
    char pad0fc[0x138 - 0xfc];
    int fromTable;          /* 0x138 */
    void Set(const char *s, int table)
    {
        str = s;
        fromTable = table;
        FUN_0010d4a8(this);
    }
};

struct Label {
    Icon *icon;
    TextWidget *text;
    int color;
};

struct Entry {
    char pad00[8];
    unsigned char locked;   /* 0x08 */
    char pad09[2];
    unsigned char hiddenA;  /* 0x0b */
    unsigned char hiddenB;  /* 0x0c */
    bool IsFree() const
    {
        bool free;
        if (locked != 0 || hiddenA != 0 || hiddenB != 0)
            free = false;
        else
            free = true;
        return free;
    }
};

struct EntryRow {
    Entry **items;
    int unk04;
    int unk08;
};

struct EntryList {
    int unk00;
    int column;             /* 0x04 */
    int row;                /* 0x08 */
    char pad0c[0x18 - 0xc];
    EntryRow *rows;         /* 0x18 */
};

struct Ability {
    int unk00;
    float level;            /* 0x04 */
};

struct Game {
    char pad000[1000];
    Ability *(*GetAbility)(int id);     /* 0x3e8 */
    char pad3ec[0x538 - 0x3ec];
    EntryList *list;                    /* 0x538 */
};

struct Settings {
    char pad0000[0x1025];
    unsigned char state[15];            /* 0x1025 */
    int State(int id) const
    {
        if (id >= 0 && id < 15)
            return state[id];
        return 1;
    }
};

struct Character {
    char pad00[0x68];
    char name[1];           /* 0x68 */
};

struct CardPanel {
    char pad0000[0x30];
    Widget *root;           /* 0x0030 */
    char pad0034[0xcd8 - 0x34];
    IconItem portrait;      /* 0x0cd8 */
    IconItem caption;       /* 0x0cec */
    IconItem unkd00[2];
    IconItem levelFrame;    /* 0x0d28 */
    IconItem levelMax;      /* 0x0d3c */
    IconItem hands[3];      /* 0x0d50 */
    char pad0d8c[0x1114 - 0xd8c];
    Label labels[5];        /* 0x1114 */
};

extern "C" {
extern const char DAT_002e0974[];
extern const char DAT_002e0978[];
extern char DAT_00341524[];
extern int DAT_0034a77c;
ColorTable *FUN_0016bc8c(void);
Game *FUN_0016bc70(void);
Settings *FUN_0016bb88(void);
Character *FUN_00193474(int id);
int FUN_0016bb98(int id, const char *name);
void FUN_000ffb3c(Icon *icon, int hidden);
const char *FUN_001fea10(int group, int table, int index);
int FUN_00216e00(ColorWords *color);
int FUN_0024dd40(int table, float value);
int FUN_000143b0(char *out, const char *format, ...);
}

extern "C" void FUN_00182ea4(CardPanel *self, int id)
{
    ColorTable *colors = FUN_0016bc8c();
    EntryList *list = FUN_0016bc70()->list;
    TextWidget *status = self->labels[1].text;
    TextWidget *unknown = self->labels[3].text;
    IconItem *portrait = &self->portrait;
    Entry *entry = list->rows[list->row].items[list->column];
    TextWidget *level = self->labels[2].text;
    TextWidget *unknownLevel = self->labels[4].text;
    Label *name = &self->labels[0];
    IconItem *caption = &self->caption;
    IconItem *levelMax = &self->levelMax;
    IconItem *levelFrame = &self->levelFrame;
    IconItem *hands = self->hands;

    if (id == 0x7ffe || id == 0x7fff) {
        self->root->Hide(1);
    } else if (!entry->IsFree()) {
        self->root->Hide(0);
        FUN_000ffb3c(portrait->icon, 0);
        portrait->icon->frame = portrait->icon->baseFrame + 23;
        name->text->Set(DAT_002e0974, 0);
        for (int i = 0; i < 3; i++)
            FUN_000ffb3c(hands[i].icon, 1);
        status->Set(DAT_002e0974, 0);
        unknown->Set(FUN_001fea10(19, 0, 0), 1);
        FUN_000ffb3c(caption->icon, 1);
        level->Set(DAT_002e0974, 0);
        unknownLevel->Set(FUN_001fea10(19, 0, 0), 1);
        FUN_000ffb3c(levelMax->icon, 1);
        FUN_000ffb3c(levelFrame->icon, 1);
    } else {
        bool isNew = false;
        if (FUN_0016bb88()->State(id) == 2)
            isNew = true;
        int hand = FUN_0016bb98(id, FUN_00193474(id)->name);
        self->root->Hide(0);
        FUN_000ffb3c(portrait->icon, 0);
        portrait->icon->frame = portrait->icon->baseFrame + id;
        name->text->Set(FUN_001fea10(11, 2, hand), 1);
        switch (hand) {
        case 1:
            name->text->SetColor(name->color);
            FUN_000ffb3c(hands[0].icon, 0);
            FUN_000ffb3c(hands[1].icon, 1);
            FUN_000ffb3c(hands[2].icon, 1);
            break;
        case 2:
            name->text->SetColor(FUN_00216e00(&colors->left));
            FUN_000ffb3c(hands[0].icon, 1);
            FUN_000ffb3c(hands[1].icon, 0);
            FUN_000ffb3c(hands[2].icon, 1);
            break;
        case 3:
            name->text->SetColor(FUN_00216e00(&colors->both));
            FUN_000ffb3c(hands[0].icon, 1);
            FUN_000ffb3c(hands[1].icon, 1);
            FUN_000ffb3c(hands[2].icon, 0);
            break;
        }
        status->Set(FUN_001fea10(11, 0, isNew + 1), 0);
        unknown->Set(DAT_002e0974, 0);
        FUN_000ffb3c(caption->icon, 0);
        if (isNew)
            caption->icon->frame = caption->icon->baseFrame + 1;
        else
            caption->icon->frame = caption->icon->baseFrame;
        int n = FUN_0024dd40(DAT_0034a77c, FUN_0016bc70()->GetAbility(id)->level);
        FUN_000ffb3c(levelFrame->icon, 0);
        if (n >= 9) {
            FUN_000ffb3c(levelMax->icon, 0);
            level->Hide(1);
        } else {
            FUN_000ffb3c(levelMax->icon, 1);
            FUN_000143b0(DAT_00341524, DAT_002e0978, n);
            level->Hide(0);
            level->Set(DAT_00341524, 0);
        }
        unknownLevel->Set(DAT_002e0974, 0);
    }
}
