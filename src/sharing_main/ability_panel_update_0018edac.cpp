/* HSTMATCH module=hstp_trans_main.prx start=0x0018edac end=0x0018f1bc symbol=FUN_0018edac lang=c++ */
/* Reconstruction by an AI agent: port of ability_panel_update_001826b8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

extern "C" void FUN_00105470(Icon *icon, int hidden);

struct IconItem {
    Icon *icon;             /* 0x00 */
    int baseFrame;          /* 0x04 */
    char pad08[0x14 - 8];
    void Hide(int hidden) { FUN_00105470(icon, hidden); }
    void SetFrame(int n)
    {
        int frame = baseFrame + n;
        icon->SetFrame(frame);
    }
};

struct TextWidget;
extern "C" void FUN_00113a50(TextWidget *text);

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
        FUN_00113a50(this);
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
void FUN_000dba70(RecordState *);
void FUN_000dbb20(RecordState *, int);
}

/* State of a character in an outfit and at a level. */
struct RecordState {
    char data[200];
    RecordState() { FUN_000dba70(this); }
    ~RecordState() { FUN_000dbb20(this, -1); }
};

extern "C" {
extern int DAT_003f3aac;
Game *FUN_00177e98(void);
Character *FUN_0019fc84(int id);
const char *FUN_0020d1e0(int group, int table, int index);
void FUN_00212e50(RecordState *, int id, int costume, int face, int racket, int extra, int withParts, int level, int form);
float FUN_00227150(int id, int table, const char *name, int kind, const RecordState *);
int FUN_00227284(int id, int table, const char *name, int kind, const RecordState *);
void FUN_002273b8(int *skills, int id, int table, const char *name);
int FUN_0025df78(int table, float value);
}

extern "C" void FUN_0018edac(SelectView *self, int id, int costume, int face, int racket, int extra, int withParts)
{
    Ability *ability = FUN_00177e98()->GetAbility(id);
    int form = FUN_00177e98()->form;
    Character *character = FUN_0019fc84(id);
    RecordState current;
    RecordState plain;
    RecordState full;
    FUN_00212e50(&current, id, costume, face, racket, extra, withParts, FUN_0025df78(DAT_003f3aac, ability->level), form);
    FUN_00212e50(&full, id, costume, face, racket, extra, 0, FUN_0025df78(DAT_003f3aac, ability->level), form);
    FUN_00212e50(&plain, id, costume, face, racket, extra, 0, 0, form);
    for (int i = 0; i < ABILITY_COUNT; i++) {
        IconItem *plainMark = &self->items[ITEM_PLAIN + i];
        IconItem *outfitMark = &self->items[ITEM_OUTFIT + i];
        float plainValue = FUN_00227150(id, 0, character->name, i, &plain);
        float baseValue = FUN_00227150(id, 0, character->name, i, 0);
        float fullValue = FUN_00227150(id, 0, character->name, i, &full);
        float currentValue = FUN_00227150(id, 0, character->name, i, &current);
        self->plain[i].value = plainValue;
        self->gain[i].value = plainValue - baseValue;
        self->full[i].value = fullValue;
        self->current[i].value = currentValue;
        int plainRank = FUN_00227284(id, 0, character->name, i, 0);
        int outfitRank = FUN_00227284(id, 0, character->name, i, &current);
        plainMark->Hide(0);
        plainMark->SetFrame(plainRank);
        outfitMark->Hide(0);
        outfitMark->SetFrame(outfitRank);
    }
    int skills[SKILL_COUNT];
    FUN_002273b8(skills, id, 0, character->name);
    for (int i = 0; i < SKILL_COUNT; i++) {
        TextWidget *text = self->skills[i].text;
        IconItem *mark = &self->items[ITEM_SKILL + i];
        if (skills[i] >= 0 && skills[i] < SKILL_KINDS) {
            text->Hide(0);
            text->Set(FUN_0020d1e0(TEXT_GROUP, TEXT_SKILLS, skills[i]), 1);
            mark->Hide(0);
            mark->SetFrame(0);
        } else if (skills[i] >= SKILL_STRONG && skills[i] < SKILL_STRONG + SKILL_KINDS) {
            text->Hide(0);
            text->Set(FUN_0020d1e0(TEXT_GROUP, TEXT_SKILLS, skills[i] - SKILL_STRONG), 1);
            mark->Hide(0);
            mark->SetFrame(1);
        } else {
            text->Hide(1);
            mark->Hide(1);
        }
    }
}
