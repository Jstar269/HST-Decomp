/* HSTMATCH module=EBOOT.BIN start=0x00183954 end=0x00184040 symbol=FUN_00183954 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Redraws the character select screen: the card of character `id`, the four by four grid of portraits with their
   frames and marks, the number panel, the four costume pictures and the "new", "locked" and hint icons. */
enum { ID_RANDOM = 0x7fff, ID_EMPTY = 0x7ffe, GRID_ROWS = 4, GRID_COLUMNS = 4 };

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

struct Cursor {
    virtual void slot0();
    virtual void Hide(int hidden);
};

struct Entry {
    int id;                 /* 0x00 */
    int unk04;
    unsigned char locked;   /* 0x08 */
    unsigned char random;   /* 0x09 */
    unsigned char empty;    /* 0x0a */
    unsigned char hiddenA;  /* 0x0b */
    unsigned char hiddenB;  /* 0x0c */
};

template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    unsigned size() const { return count; }
    T &operator[](unsigned i) { return data[i]; }
};

typedef Vector<Entry *> EntryRow;

struct EntryList {
    int unk00;
    int column;             /* 0x04 */
    int row;                /* 0x08 */
    char pad0c[0x18 - 0xc];
    Vector<EntryRow> rows;  /* 0x18 */
};

struct Picture;

struct Game {
    char pad000[0x548];
    int (*GetCostume)(int id);  /* 0x548 */
    char pad54c[0x55c - 0x54c];
    int *chosen;                /* 0x55c */
};

struct SelectView {
    char pad0000[0x44];
    IconItem items[212];    /* 0x0044 */
    char pad10d4[0x1180 - 0x10d4];
    Cursor *cursor;         /* 0x1180 */
    char pad1184[0x1228 - 0x1184];
    Picture *pictures[4];   /* 0x1228 */
};

struct PictureLoader;

extern "C" {
void *FUN_00193474(int id);
Game *FUN_0016bc70(void);
void FUN_00182ea4(SelectView *self, int id);
void FUN_0010b980(Cursor *cursor, int index, int animate);
void FUN_000ffb3c(Icon *icon, int hidden);
void FUN_00182ac8(SelectView *self, int id);
void *FUN_00051450(Picture *picture);
void *FUN_000114c0(void *p, int value, unsigned size);
PictureLoader *FUN_0018b804(void);
void FUN_0018c39c(PictureLoader *loader, Picture *picture, int id, int costume);
int FUN_00175464(Game *game);
void FUN_001833f4(SelectView *self, int id, int costume, int animate, EntryList *list);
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

extern "C" void FUN_00183954(SelectView *self, bool withPanel, bool withDigits, bool withGrid, EntryList *list, int id)
{
    int column = list->column;
    int row = list->row;
    FUN_00193474(id);
    Entry *entry = list->rows[list->row][list->column];
    int chosen = *FUN_0016bc70()->chosen;
    FUN_00182ea4(self, id);
    if (withGrid) {
        self->cursor->Hide(0);
        FUN_0010b980(self->cursor, column + row * GRID_COLUMNS, 0);
        for (int r = 0; r < GRID_ROWS; r++) {
            for (int c = 0; c < GRID_COLUMNS; c++) {
                int index = c + r * GRID_COLUMNS;
                IconItem *portrait = &self->items[75 + index];
                IconItem *frame = &self->items[59 + index];
                IconItem *lock = &self->items[11 + index];
                IconItem *mark = &self->items[43 + index];
                IconItem *ring = &self->items[27 + index];
                FUN_000ffb3c(lock->icon, 1);
                FUN_000ffb3c(mark->icon, 1);
                FUN_000ffb3c(ring->icon, 1);
                if (r < list->rows.size() && c < list->rows[r].size()) {
                    Entry *cell = list->rows[r][c];
                    int cellId = cell->id;
                    if (cell->hiddenA)
                        FUN_000ffb3c(lock->icon, 0);
                    if (chosen >= 0 && chosen == cellId)
                        FUN_000ffb3c(ring->icon, 0);
                    if (cell->random) {
                        FUN_000ffb3c(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + 20;
                        if (column == c && row == r) {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    } else if (cell->empty) {
                        FUN_000ffb3c(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + 19;
                        if (column == c && row == r) {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    } else if (cell->locked) {
                        FUN_000ffb3c(portrait->icon, 1);
                        FUN_000ffb3c(frame->icon, 0);
                        frame->icon->SetFrames(frame->frame + 2);
                    } else {
                        FUN_000ffb3c(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + cellId;
                        if (cell->hiddenA) {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 1);
                        } else if (cell->hiddenB) {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 1);
                            FUN_000ffb3c(mark->icon, 0);
                        } else if (column == c && row == r) {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_000ffb3c(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    }
                } else {
                    FUN_000ffb3c(portrait->icon, 1);
                    FUN_000ffb3c(frame->icon, 1);
                }
            }
        }
    }
    if (withDigits)
        FUN_00182ac8(self, id);
    if (id >= 0 && id < 15) {
        for (int i = 0; i < 4; i++) {
            FUN_000114c0(FUN_00051450(self->pictures[i]), 0, 0x2000);
            FUN_0018c39c(FUN_0018b804(), self->pictures[i], id, i);
        }
    }
    {
        IconItem *a = &self->items[1];
        IconItem *b = &self->items[2];
        if (FUN_00175464(FUN_0016bc70())) {
            FUN_000ffb3c(a->icon, 0);
            FUN_000ffb3c(b->icon, 0);
        } else {
            FUN_000ffb3c(a->icon, 1);
            FUN_000ffb3c(b->icon, 1);
        }
    }
    {
        IconItem *a = &self->items[163];
        IconItem *b = &self->items[164];
        if (FUN_00175464(FUN_0016bc70())) {
            FUN_000ffb3c(a->icon, 0);
            FUN_000ffb3c(b->icon, 0);
        } else {
            FUN_000ffb3c(a->icon, 1);
            FUN_000ffb3c(b->icon, 1);
        }
    }
    if (id == ID_EMPTY) {
        FUN_000ffb3c(self->items[10].icon, 0);
        FUN_000ffb3c(self->items[8].icon, 0);
        FUN_000ffb3c(self->items[9].icon, 0);
    } else {
        FUN_000ffb3c(self->items[10].icon, 1);
        FUN_000ffb3c(self->items[8].icon, 1);
        FUN_000ffb3c(self->items[9].icon, 1);
    }
    {
        IconItem *hidden = &self->items[211];
        if (entry->hiddenA || entry->hiddenB)
            FUN_000ffb3c(hidden->icon, 0);
        else
            FUN_000ffb3c(hidden->icon, 1);
    }
    {
        IconItem *locked = &self->items[210];
        if (entry->locked)
            FUN_000ffb3c(locked->icon, 0);
        else
            FUN_000ffb3c(locked->icon, 1);
    }
    if (withPanel)
        FUN_001833f4(self, id, GetCostume(id), 1, list);
}
