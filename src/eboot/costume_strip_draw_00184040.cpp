/* HSTMATCH module=EBOOT.BIN start=0x00184040 end=0x00184884 symbol=FUN_00184040 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Redraws the costume strip of the character select screen for character `id`: the costume name, the ten costume
   pictures with their frames, the two scroll arrows and the row of page dots. A locked or empty character gets the
   "unknown" name and an unselected strip. */
enum { ID_RANDOM = 0x7fff, ID_EMPTY = 0x7ffe, STRIP_CELLS = 10, STRIP_DOTS = 12 };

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

struct TextWidget;
extern "C" void FUN_0010d4a8(TextWidget *text);

struct TextWidget {
    char pad000[0xf8];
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
    int unk00;
    TextWidget *text;       /* 0x04 */
    int color;              /* 0x08 */
};

struct Entry {
    int id;                 /* 0x00 */
    int unk04;
    unsigned char locked;   /* 0x08 */
    unsigned char random;   /* 0x09 */
    unsigned char empty;    /* 0x0a */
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

template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    unsigned size() const { return count; }
    T &operator[](unsigned i) { return data[i]; }
};

struct EntryList {
    int unk00;
    int column;                     /* 0x04 */
    int row;                        /* 0x08 */
    char pad0c[0x18 - 0xc];
    Vector< Vector<Entry *> > rows; /* 0x18 */
};

struct Game {
    char pad000[0x538];
    EntryList *list;            /* 0x538 */
    char pad53c[0x548 - 0x53c];
    int (*GetCostume)(int id);  /* 0x548 */
    char pad54c[0x564 - 0x54c];
    int cell;                   /* 0x564 */
    int slide;                  /* 0x568 */
};

struct SelectView {
    char pad0000[0x44];
    IconItem items[212];    /* 0x0044 */
    char pad10d4[0x10fc - 0x10d4];
    Label labels[8];        /* 0x10fc */
};

extern "C" {
extern const char DAT_002e0974[];
Game *FUN_0016bc70(void);
void *FUN_0016bb88(void);
void FUN_000ffb3c(Icon *icon, int hidden);
const char *FUN_001fea10(int group, int table, int index);
int FUN_00170930(Game *game, int cell, int step, int);
int FUN_0017916c(Game *game);
int FUN_00179150(Game *game, int index);
Entry *FUN_00179178(Game *game, int index);
void FUN_00182ac8(SelectView *self, int id);
void FUN_001833f4(SelectView *self, int id, int costume, int animate, EntryList *list);
void FUN_0018379c(SelectView *self, int costume, int, bool animate);
void FUN_00186ee8(SelectView *self, int index);
int FUN_00218ab0(int value);
void FUN_00218b18(IconItem *item, int costume);
}

static inline int GetCostume(int id)
{
    Game *game = FUN_0016bc70();
    int costume;
    if (id != ID_RANDOM && id != ID_EMPTY)
        costume = game->GetCostume(id);
    else
        costume = 0;
    return costume;
}

static inline EntryList *GetList() { return FUN_0016bc70()->list; }

extern "C" void FUN_00184040(SelectView *self, int id, bool withSlide, bool withCostume, bool withCard, bool animate)
{
    EntryList *list = GetList();
    Entry *entry = list->rows[list->row][list->column];
    if (id == ID_RANDOM || id == ID_EMPTY || !entry->IsFree()) {
        TextWidget *name = self->labels[1].text;
        TextWidget *shortName = self->labels[0].text;
        name->Set(DAT_002e0974, 0);
        shortName->Set(FUN_001fea10(19, 0, 0), 1);
        FUN_000ffb3c(self->items[146].icon, 1);
        FUN_00186ee8(self, 0);
        for (int i = 0; i < STRIP_CELLS; i++) {
            IconItem *picture = &self->items[123 + i];
            IconItem *frame = &self->items[133 + i];
            IconItem *lock = &self->items[103 + i];
            IconItem *mark = &self->items[113 + i];
            FUN_000ffb3c(mark->icon, 1);
            if (i < (unsigned)FUN_0017916c(FUN_0016bc70())) {
                int value = FUN_00179150(FUN_0016bc70(), i);
                Entry *cell = FUN_00179178(FUN_0016bc70(), i);
                if (cell->locked) {
                    FUN_000ffb3c(picture->icon, 1);
                    FUN_000ffb3c(frame->icon, 1);
                    FUN_000ffb3c(lock->icon, 0);
                    lock->icon->SetFrames(lock->frame + 2);
                } else if (cell->hiddenB) {
                    FUN_000ffb3c(picture->icon, 0);
                    int n = FUN_00218ab0(value);
                    picture->icon->frame = picture->icon->baseFrame + n;
                    FUN_000ffb3c(frame->icon, 0);
                    frame->icon->SetFrames(frame->frame + 2);
                    FUN_000ffb3c(lock->icon, 1);
                    FUN_000ffb3c(mark->icon, 0);
                } else {
                    FUN_000ffb3c(picture->icon, 0);
                    int n = FUN_00218ab0(value);
                    picture->icon->frame = picture->icon->baseFrame + n;
                    FUN_000ffb3c(frame->icon, 0);
                    frame->icon->SetFrames(frame->frame + 2);
                    FUN_000ffb3c(lock->icon, 1);
                }
            } else {
                FUN_000ffb3c(picture->icon, 1);
                FUN_000ffb3c(frame->icon, 1);
                FUN_000ffb3c(lock->icon, 1);
            }
        }
        FUN_000ffb3c(self->items[144].icon, 1);
        FUN_000ffb3c(self->items[145].icon, 1);
        int count = FUN_0017916c(FUN_0016bc70());
        for (int i = 0; i < STRIP_DOTS; i++) {
            IconItem *dot = &self->items[147 + i];
            if (count <= i)
                FUN_000ffb3c(dot->icon, 1);
            else
                FUN_000ffb3c(dot->icon, 0);
            dot->icon->frame = dot->icon->baseFrame + 1;
        }
    } else {
        int costume = GetCostume(id);
        FUN_0016bc70();
        int slide = FUN_0016bc70()->slide;
        int current = FUN_0016bc70()->cell;
        FUN_0016bb88();
        int previous = FUN_00170930(FUN_0016bc70(), current, -1, 0);
        int next = FUN_00170930(FUN_0016bc70(), current, 1, 0);
        TextWidget *name = self->labels[1].text;
        TextWidget *shortName = self->labels[0].text;
        if (costume / 10 == 0 || costume / 10 == 50) {
            name->Set(DAT_002e0974, 0);
            shortName->Set(FUN_001fea10(13, 1, costume), 1);
        } else {
            name->Set(FUN_001fea10(13, 1, costume), 1);
            shortName->Set(DAT_002e0974, 0);
        }
        FUN_00218b18(&self->items[146], costume);
        if (withCostume) {
            if (withCard)
                FUN_001833f4(self, id, costume, 0, list);
            else
                FUN_0018379c(self, costume, 0, animate);
        }
        if (withSlide)
            FUN_00186ee8(self, slide);
        for (int i = 0; i < STRIP_CELLS; i++) {
            IconItem *picture = &self->items[123 + i];
            IconItem *frame = &self->items[133 + i];
            IconItem *lock = &self->items[103 + i];
            IconItem *mark = &self->items[113 + i];
            FUN_000ffb3c(mark->icon, 1);
            if (i < (unsigned)FUN_0017916c(FUN_0016bc70())) {
                int value = FUN_00179150(FUN_0016bc70(), i);
                Entry *cell = FUN_00179178(FUN_0016bc70(), i);
                if (cell->locked) {
                    FUN_000ffb3c(picture->icon, 1);
                    FUN_000ffb3c(frame->icon, 1);
                    FUN_000ffb3c(lock->icon, 0);
                    lock->icon->SetFrames(lock->frame + 2);
                } else {
                    if (cell->hiddenB)
                        FUN_000ffb3c(mark->icon, 0);
                    FUN_000ffb3c(picture->icon, 0);
                    int n = FUN_00218ab0(value);
                    picture->icon->frame = picture->icon->baseFrame + n;
                    if (current == i) {
                        FUN_000ffb3c(frame->icon, 0);
                        frame->icon->SetFrames(frame->frame);
                        FUN_000ffb3c(lock->icon, 0);
                        lock->icon->SetFrames(lock->frame);
                    } else {
                        FUN_000ffb3c(frame->icon, 0);
                        frame->icon->SetFrames(frame->frame + 2);
                        FUN_000ffb3c(lock->icon, 1);
                    }
                }
            } else {
                FUN_000ffb3c(picture->icon, 1);
                FUN_000ffb3c(frame->icon, 1);
                FUN_000ffb3c(lock->icon, 0);
                lock->icon->SetFrames(lock->frame + 2);
            }
        }
        {
            IconItem *left = &self->items[144];
            IconItem *right = &self->items[145];
            if (current != previous)
                FUN_000ffb3c(left->icon, 0);
            else
                FUN_000ffb3c(left->icon, 1);
            if (current != next)
                FUN_000ffb3c(right->icon, 0);
            else
                FUN_000ffb3c(right->icon, 1);
        }
        int count = FUN_0017916c(FUN_0016bc70());
        for (int i = 0; i < STRIP_DOTS; i++) {
            IconItem *dot = &self->items[147 + i];
            if (count <= i) {
                FUN_000ffb3c(dot->icon, 1);
            } else {
                FUN_000ffb3c(dot->icon, 0);
                Entry *cell = FUN_00179178(FUN_0016bc70(), i);
                if (current == i)
                    dot->icon->frame = dot->icon->baseFrame;
                else if (!cell->IsFree())
                    dot->icon->frame = dot->icon->baseFrame + 1;
                else
                    dot->icon->frame = dot->icon->baseFrame + 2;
            }
        }
        FUN_00182ac8(self, id);
    }
}
