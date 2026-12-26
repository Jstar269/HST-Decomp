/* HSTMATCH module=hstp_trans_main.prx start=0x0017f918 end=0x0017fd40 symbol=FUN_0017f918 lang=c++ */
/* Reconstruction by an AI agent: port of item_lists_rebuild_0017358c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Rebuilds the racket and shoe lists for the chosen character: the first cell becomes the character's own item, the
   other cells are copied without that item (shoes also without the ones for the other sex), and the string list is
   picked by the character's level. */
enum { ITEM_RACKET = 1, ITEM_SHOES = 2, ITEM_NONE = 0x7fffffff };

struct Element {
    char pad00[0x62];
    signed char sex : 4;    /* 0x62 */
};

struct Cell {
    int id;                 /* 0x00 */
    int index;              /* 0x04 */
    bool locked;            /* 0x08 */
    bool isNew;             /* 0x09 */
    bool unk0a;             /* 0x0a */
    bool unk0b;             /* 0x0b */
    bool unk0c;             /* 0x0c */
    Element *element;       /* 0x10 */
    void Set(int newId, Element *newElement)
    {
        id = newId;
        index = -1;
        element = newElement;
        locked = false;
        isNew = false;
        unk0a = false;
        unk0c = false;
    }
    Cell &operator=(const Cell &other)
    {
        id = other.id;
        index = other.index;
        locked = other.locked;
        isNew = other.isNew;
        unk0a = other.unk0a;
        unk0b = other.unk0b;
        unk0c = other.unk0c;
        element = other.element;
        return *this;
    }
};

struct CellIter {
    Cell **p;
    CellIter(Cell **q) : p(q) {}
    CellIter(const CellIter &other) : p(other.p) {}
};

static inline bool operator==(CellIter a, CellIter b) { return a.p == b.p; }
static inline bool operator!=(CellIter a, CellIter b) { return !(a.p == b.p); }

struct CellList {
    Cell **data;
    unsigned count;
    unsigned capacity;
    Cell **begin() { return data; }
    Cell **end() { return data + count; }
};

struct Character {
    char pad00[0x24];
    unsigned char sex;      /* 0x24 */
};

struct Ability {
    int unk00;
    float level;            /* 0x04 */
};

struct Game {
    char pad000[0x1b0];
    CellList stringsLow;    /* 0x1b0 */
    CellList stringsMid;    /* 0x1bc */
    CellList stringsHigh;   /* 0x1c8 */
    CellList *strings;      /* 0x1d4 */
    CellList rackets;       /* 0x1d8 */
    CellList racketsShown;  /* 0x1e4 */
    CellList shoes;         /* 0x1f0 */
    CellList shoesShown;    /* 0x1fc */
    char pad208[1000 - 0x208];
    Ability *(*GetAbility)(int id);     /* 0x3e8 */
    char pad3ec[0x5dc - 0x3ec];
    int racketCount;        /* 0x5dc */
    char pad5e0[0x5f0 - 0x5e0];
    int shoeCount;          /* 0x5f0 */
};

extern "C" {
extern void *DAT_003e1e48;
extern int DAT_003f3aac;
Character *FUN_0019fc84(int id);
int FUN_001c96a0(int kind, int id);
Element *FUN_000dca74(void *table, int group, int index);
int FUN_0025df78(int table, float value);
int FUN_0025e0c0(int table, int feature, int level);
}

struct ItemKindBase {
    int kind;
};

struct ItemKind : ItemKindBase {
    ItemKind(int k) { kind = k; }
};

/* The item a character owns of one kind; ITEM_NONE for the kinds without one. */
static inline int OwnItemOf(ItemKindBase *base, int kind, int id)
{
    int item = ITEM_NONE;
    switch (base->kind) {
    case ITEM_RACKET:
    case ITEM_SHOES:
        item = FUN_001c96a0(kind, id);
        break;
    }
    return item;
}

static inline int OwnItem(int kind, int id)
{
    ItemKind itemKind(kind);
    return OwnItemOf(&itemKind, kind, id);
}

extern "C" void FUN_0017f918(Game *self, int id)
{
    if (id == 0x7ffe || id == 0x7fff) {
        self->strings = &self->stringsLow;
        return;
    }
    Character *character = FUN_0019fc84(id);
    {
        int own = OwnItem(ITEM_RACKET, id);
        Element *element = FUN_000dca74(DAT_003e1e48, ITEM_RACKET, own);
        Cell **out;
        Cell **it;
        int n = 0;
        it = self->rackets.begin();
        out = self->racketsShown.begin();
        for (; CellIter(it) != self->rackets.end();) {
            if (CellIter(it) == self->rackets.begin()) {
                (*it)->Set(own, element);
                n++;
                **out = **it;
                ++it;
                ++out;
            } else if (own == (*it)->id) {
                ++it;
            } else {
                **out = **it;
                ++it;
                ++out;
                n++;
            }
        }
        self->racketCount = n;
    }
    {
        int own = OwnItem(ITEM_SHOES, id);
        Element *element = FUN_000dca74(DAT_003e1e48, ITEM_SHOES, own);
        Cell **out;
        Cell **it;
        int n = 0;
        it = self->shoes.begin();
        out = self->shoesShown.begin();
        for (; CellIter(it) != self->shoes.end();) {
            if (CellIter(it) == self->shoes.begin()) {
                (*it)->Set(own, element);
                n++;
                **out = **it;
                ++it;
                ++out;
            } else {
                Cell *cell = *it;
                Element *other = cell->element;
                if (character->sex == 1 && other->sex == 1) {
                    ++it;
                    continue;
                }
                if (character->sex == 0 && other->sex == 2) {
                    ++it;
                    continue;
                }
                if (own == cell->id) {
                    ++it;
                    continue;
                }
                **out = *cell;
                ++it;
                ++out;
                n++;
            }
        }
        self->shoeCount = n;
    }
    int level = FUN_0025df78(DAT_003f3aac, self->GetAbility(id)->level);
    if (FUN_0025e0c0(DAT_003f3aac, 16, level))
        self->strings = &self->stringsHigh;
    else if (FUN_0025e0c0(DAT_003f3aac, 5, level))
        self->strings = &self->stringsMid;
    else
        self->strings = &self->stringsLow;
}
