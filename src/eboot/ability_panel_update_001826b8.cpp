/* HSTMATCH module=EBOOT.BIN start=0x001826b8 end=0x00182ac8 symbol=FUN_001826b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Fills the ability panel of the select screen for character `id` in the given outfit: the five ability gauges (plain
   value, gain at the present level, gain of the outfit, both) with their marks, and the names of the four skills. */
enum {
    ABILITY_COUNT = 5, SKILL_COUNT = 4, SKILL_KINDS = 13, SKILL_STRONG = 14, TEXT_GROUP = 11, TEXT_SKILLS = 3,
    ITEM_PLAIN = 174, ITEM_OUTFIT = 179, ITEM_SKILL = 206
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

extern "C" void FUN_000ffb3c(Icon *icon, int hidden);

struct IconItem {
    Icon *icon;             /* 0x00 */
    int baseFrame;          /* 0x04 */
    char pad08[0x14 - 8];
    void Hide(int hidden) { FUN_000ffb3c(icon, hidden); }
    void SetFrame(int n)
    {
        int frame = baseFrame + n;
        icon->SetFrame(frame);
    }
};

struct TextWidget;
extern "C" void FUN_0010d4a8(TextWidget *text);

struct TextWidget {
    virtual void slot0();
    virtual void Hide(int hidden);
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

struct Gauge {
    float value;
    float shown;
};

struct SelectView {
    char pad0000[0x44];
    IconItem items[215];    /* 0x0044 */
    char pad1110[0x1150 - 0x1110];
    Label skills[SKILL_COUNT]; /* 0x1150 */
    char pad1180[0x118c - 0x1180];
    Gauge plain[ABILITY_COUNT]; /* 0x118c */
    Gauge gain[ABILITY_COUNT]; /* 0x11b4 */
    Gauge full[ABILITY_COUNT]; /* 0x11dc */
    Gauge current[ABILITY_COUNT]; /* 0x1204 */
};

struct Ability {
    int unk00;
    float level;            /* 0x04 */
};

struct Game {
    char pad000[0x8c];
    int form;               /* 0x08c */
    char pad090[0x3e8 - 0x90];
    Ability *(*GetAbility)(int id); /* 0x3e8 */
};

struct Character {
    char pad00[0x68];
    char name[1];           /* 0x68 */
};

struct RecordState;
extern "C" {
void FUN_000d7d80(RecordState *);
void FUN_000d7e30(RecordState *, int);
}

/* State of a character in an outfit and at a level. */
struct RecordState {
    char data[200];
    RecordState() { FUN_000d7d80(this); }
    ~RecordState() { FUN_000d7e30(this, -1); }
};

extern "C" {
extern int DAT_0034a77c;
Game *FUN_0016bc70(void);
Character *FUN_00193474(int id);
const char *FUN_001fea10(int group, int table, int index);
void FUN_002045e8(RecordState *, int id, int costume, int face, int racket, int extra, int withParts, int level, int form);
float FUN_002180a8(int id, int table, const char *name, int kind, const RecordState *);
int FUN_002181a4(int id, int table, const char *name, int kind, const RecordState *);
void FUN_002182a0(int *skills, int id, int table, const char *name);
int FUN_0024dd40(int table, float value);
}

extern "C" void FUN_001826b8(SelectView *self, int id, int costume, int face, int racket, int extra, int withParts)
{
    Ability *ability = FUN_0016bc70()->GetAbility(id);
    int form = FUN_0016bc70()->form;
    Character *character = FUN_00193474(id);
    RecordState current;
    RecordState plain;
    RecordState full;
    FUN_002045e8(&current, id, costume, face, racket, extra, withParts, FUN_0024dd40(DAT_0034a77c, ability->level), form);
    FUN_002045e8(&full, id, costume, face, racket, extra, 0, FUN_0024dd40(DAT_0034a77c, ability->level), form);
    FUN_002045e8(&plain, id, costume, face, racket, extra, 0, 0, form);
    for (int i = 0; i < ABILITY_COUNT; i++) {
        IconItem *plainMark = &self->items[ITEM_PLAIN + i];
        IconItem *outfitMark = &self->items[ITEM_OUTFIT + i];
        float plainValue = FUN_002180a8(id, 0, character->name, i, &plain);
        float baseValue = FUN_002180a8(id, 0, character->name, i, 0);
        float fullValue = FUN_002180a8(id, 0, character->name, i, &full);
        float currentValue = FUN_002180a8(id, 0, character->name, i, &current);
        self->plain[i].value = plainValue;
        self->gain[i].value = plainValue - baseValue;
        self->full[i].value = fullValue;
        self->current[i].value = currentValue;
        int plainRank = FUN_002181a4(id, 0, character->name, i, 0);
        int outfitRank = FUN_002181a4(id, 0, character->name, i, &current);
        plainMark->Hide(0);
        plainMark->SetFrame(plainRank);
        outfitMark->Hide(0);
        outfitMark->SetFrame(outfitRank);
    }
    int skills[SKILL_COUNT];
    FUN_002182a0(skills, id, 0, character->name);
    for (int i = 0; i < SKILL_COUNT; i++) {
        TextWidget *text = self->skills[i].text;
        IconItem *mark = &self->items[ITEM_SKILL + i];
        if (skills[i] >= 0 && skills[i] < SKILL_KINDS) {
            text->Hide(0);
            text->Set(FUN_001fea10(TEXT_GROUP, TEXT_SKILLS, skills[i]), 1);
            mark->Hide(0);
            mark->SetFrame(0);
        } else if (skills[i] >= SKILL_STRONG && skills[i] < SKILL_STRONG + SKILL_KINDS) {
            text->Hide(0);
            text->Set(FUN_001fea10(TEXT_GROUP, TEXT_SKILLS, skills[i] - SKILL_STRONG), 1);
            mark->Hide(0);
            mark->SetFrame(1);
        } else {
            text->Hide(1);
            mark->Hide(1);
        }
    }
}
