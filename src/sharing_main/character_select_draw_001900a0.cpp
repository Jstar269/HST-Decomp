/* HSTMATCH module=hstp_trans_main.prx start=0x001900a0 end=0x0019078c symbol=FUN_001900a0 lang=c++ */
/* Reconstruction by an AI agent: port of character_select_draw_00183954.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
void *FUN_0019fc84(int id);
Game *FUN_00177e98(void);
void FUN_0018f598(SelectView *self, int id);
void FUN_00111b58(Cursor *cursor, int index, int animate);
void FUN_00105470(Icon *icon, int hidden);
void FUN_0018f1bc(SelectView *self, int id);
void *FUN_00051df0(Picture *picture);
void *FUN_000114c0(void *p, int value, unsigned size);
PictureLoader *FUN_00197fb4(void);
void FUN_00198b4c(PictureLoader *loader, Picture *picture, int id, int costume);
int FUN_001818a8(Game *game);
void FUN_0018fae8(SelectView *self, int id, int costume, int animate, EntryList *list);
}

static inline int GetCostume(int id)
{
    Game *game = FUN_00177e98();
    int costume;
    if (id != ID_RANDOM && id != ID_EMPTY)
        costume = game->GetCostume(id);
    else
        costume = 0;
    return costume;
}

extern "C" void FUN_001900a0(SelectView *self, bool withPanel, bool withDigits, bool withGrid, EntryList *list, int id)
{
    int column = list->column;
    int row = list->row;
    FUN_0019fc84(id);
    Entry *entry = list->rows[list->row][list->column];
    int chosen = *FUN_00177e98()->chosen;
    FUN_0018f598(self, id);
    if (withGrid) {
        self->cursor->Hide(0);
        FUN_00111b58(self->cursor, column + row * GRID_COLUMNS, 0);
        for (int r = 0; r < GRID_ROWS; r++) {
            for (int c = 0; c < GRID_COLUMNS; c++) {
                int index = c + r * GRID_COLUMNS;
                IconItem *portrait = &self->items[75 + index];
                IconItem *frame = &self->items[59 + index];
                IconItem *lock = &self->items[11 + index];
                IconItem *mark = &self->items[43 + index];
                IconItem *ring = &self->items[27 + index];
                FUN_00105470(lock->icon, 1);
                FUN_00105470(mark->icon, 1);
                FUN_00105470(ring->icon, 1);
                if (r < list->rows.size() && c < list->rows[r].size()) {
                    Entry *cell = list->rows[r][c];
                    int cellId = cell->id;
                    if (cell->hiddenA)
                        FUN_00105470(lock->icon, 0);
                    if (chosen >= 0 && chosen == cellId)
                        FUN_00105470(ring->icon, 0);
                    if (cell->random) {
                        FUN_00105470(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + 20;
                        if (column == c && row == r) {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    } else if (cell->empty) {
                        FUN_00105470(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + 19;
                        if (column == c && row == r) {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    } else if (cell->locked) {
                        FUN_00105470(portrait->icon, 1);
                        FUN_00105470(frame->icon, 0);
                        frame->icon->SetFrames(frame->frame + 2);
                    } else {
                        FUN_00105470(portrait->icon, 0);
                        portrait->icon->frame = portrait->icon->baseFrame + cellId;
                        if (cell->hiddenA) {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 1);
                        } else if (cell->hiddenB) {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 1);
                            FUN_00105470(mark->icon, 0);
                        } else if (column == c && row == r) {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame);
                        } else {
                            FUN_00105470(frame->icon, 0);
                            frame->icon->SetFrames(frame->frame + 5);
                        }
                    }
                } else {
                    FUN_00105470(portrait->icon, 1);
                    FUN_00105470(frame->icon, 1);
                }
            }
        }
    }
    if (withDigits)
        FUN_0018f1bc(self, id);
    if (id >= 0 && id < 15) {
        for (int i = 0; i < 4; i++) {
            FUN_000114c0(FUN_00051df0(self->pictures[i]), 0, 0x2000);
            FUN_00198b4c(FUN_00197fb4(), self->pictures[i], id, i);
        }
    }
    {
        IconItem *a = &self->items[1];
        IconItem *b = &self->items[2];
        if (FUN_001818a8(FUN_00177e98())) {
            FUN_00105470(a->icon, 0);
            FUN_00105470(b->icon, 0);
        } else {
            FUN_00105470(a->icon, 1);
            FUN_00105470(b->icon, 1);
        }
    }
    {
        IconItem *a = &self->items[163];
        IconItem *b = &self->items[164];
        if (FUN_001818a8(FUN_00177e98())) {
            FUN_00105470(a->icon, 0);
            FUN_00105470(b->icon, 0);
        } else {
            FUN_00105470(a->icon, 1);
            FUN_00105470(b->icon, 1);
        }
    }
    if (id == ID_EMPTY) {
        FUN_00105470(self->items[10].icon, 0);
        FUN_00105470(self->items[8].icon, 0);
        FUN_00105470(self->items[9].icon, 0);
    } else {
        FUN_00105470(self->items[10].icon, 1);
        FUN_00105470(self->items[8].icon, 1);
        FUN_00105470(self->items[9].icon, 1);
    }
    {
        IconItem *hidden = &self->items[211];
        if (entry->hiddenA || entry->hiddenB)
            FUN_00105470(hidden->icon, 0);
        else
            FUN_00105470(hidden->icon, 1);
    }
    {
        IconItem *locked = &self->items[210];
        if (entry->locked)
            FUN_00105470(locked->icon, 0);
        else
            FUN_00105470(locked->icon, 1);
    }
    if (withPanel)
        FUN_0018fae8(self, id, GetCostume(id), 1, list);
}
