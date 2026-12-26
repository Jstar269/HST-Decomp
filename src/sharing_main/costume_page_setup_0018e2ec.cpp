/* HSTMATCH module=hstp_trans_main.prx start=0x0018e2ec end=0x0018e8a4 symbol=FUN_0018e2ec lang=c++ */
/* Reconstruction by an AI agent: port of costume_page_setup_00181bf8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Sets up the costume page of the select screen for character `id`: rebuilds the costume and the face lists without
   the character's own ones, places the three rows in the page and looks which of them have choices. */
enum {
    LIST_COLUMNS = 4, ROW_COUNT = 3, MODE_FIVE_ROWS = 5, FIELD_COSTUME = 1, FIELD_FACE = 2, GROUP_FACE = 2
};

struct Pane {
    char pad00[4];
    short x;                /* 0x04 */
    short y;                /* 0x06 */
    short right;            /* 0x08 */
    short bottom;           /* 0x0a */
    short Height() const { return bottom - y; }
    void SetY(short v)
    {
        short delta = v - y;
        y = v;
        bottom += delta;
    }
};

struct PaneItem {
    Pane *pane;
    char pad04[0x14 - 4];
    void SetY(short y)
    {
        pane->SetY(y);
    }
    short Height() const { return pane->Height(); }
};

struct TextWidget {
    char pad00[0x64];
    float y;                /* 0x64 */
};

struct Label {
    Pane *pane;
    TextWidget *text;
    int color;
};

struct ListItem {
    int id;
    int kind;
    int x;                  /* 0x08 */
    int y;                  /* 0x0c */
    int unk10;
};

struct ListPane {
    char pad000[0x104];
    int count;              /* 0x104 */
};

struct List {
    ListPane *pane;
    ListItem *source;
    ListItem *items;
};

struct Page {
    char pad0000[0x1f48];
    void *root;             /* 0x1f48 */
    PaneItem items[109];    /* 0x1f4c */
    Label labels[3];        /* 0x27d0 */
    char pad27f4[0x2888 - 0x27f4];
    List costumes;          /* 0x2888 */
    List faces;             /* 0x2894 */
    char pad28a0[0x2a18 - 0x28a0];
    int top;                /* 0x2a18 */
    int height;             /* 0x2a1c */
    int rowHeight;          /* 0x2a20 */
    char pad2a24[0x2a2c - 0x2a24];
    unsigned char hasChoice[4]; /* 0x2a2c */
};

struct Character {
    char pad00[0x24];
    unsigned char sex;      /* 0x24 */
};

struct Face {
    char pad00[0x62];
    signed char sex : 4;    /* 0x62 */
};

struct Game {
    char pad000[0x5bc];
    int mode;               /* 0x5bc */
};

extern "C" {
extern void *DAT_003e1e48;
int FUN_001c96a0(int field, int id);
Character *FUN_0019fc84(int id);
void *FUN_000114c0(void *, int, unsigned);
Game *FUN_00177e98(void);
int FUN_0018581c(Game *, int);
int FUN_00185884(Game *, int);
Face *FUN_000dca74(void *, int group, int id);
void FUN_00108dac(void *);
unsigned char FUN_0017c0b0(Game *);
unsigned char FUN_0017c15c(Game *);
unsigned char FUN_0017c208(Game *);
}

extern "C" void FUN_0018e2ec(Page *self, int id)
{
    int ownCostume = FUN_001c96a0(FIELD_COSTUME, id);
    int ownFace = FUN_001c96a0(FIELD_FACE, id);
    Character *character = FUN_0019fc84(id);
    FUN_000114c0(self->costumes.items, 0, self->costumes.pane->count * sizeof(ListItem));
    FUN_000114c0(self->faces.items, 0, self->faces.pane->count * sizeof(ListItem));
    int stepX = self->items[37].pane->x - self->items[36].pane->x;
    int stepY = self->items[40].pane->y - self->items[36].pane->y;
    int n = 0;
    for (int i = 0; i < self->costumes.pane->count; i++) {
        ListItem *source = &self->costumes.source[i];
        int costume = FUN_0018581c(FUN_00177e98(), i);
        if (i == 0 || costume != ownCostume) {
            ListItem *item = &self->costumes.items[n];
            *item = *source;
            item->x = n % LIST_COLUMNS * stepX;
            item->y = n / LIST_COLUMNS * stepY;
            n++;
        }
    }
    n = 0;
    for (int i = 0; i < self->faces.pane->count; i++) {
        ListItem *source = &self->faces.source[i];
        int id = FUN_00185884(FUN_00177e98(), i);
        if (i != 0 && id == ownFace)
            continue;
        Face *face = FUN_000dca74(DAT_003e1e48, GROUP_FACE, id);
        if (character->sex == 1 && face->sex == 1)
            continue;
        if (character->sex == 0 && face->sex == 2)
            continue;
        ListItem *item = &self->faces.items[n];
        *item = *source;
        item->x = n % LIST_COLUMNS * stepX;
        item->y = n / LIST_COLUMNS * stepY;
        n++;
    }
    PaneItem *first = &self->items[7];
    PaneItem *second = &self->items[8];
    PaneItem *third = &self->items[9];
    int top = self->top;
    int height = self->height;
    int rowHeight = self->rowHeight;
    int y0, y1, y2;
    if (FUN_00177e98()->mode == MODE_FIVE_ROWS) {
        int gap = (height - rowHeight * 4) / 5;
        y0 = top + gap + rowHeight / 2;
        y1 = top + gap * 2 + rowHeight + rowHeight / 2;
        y2 = top + gap * 3 + rowHeight * 2 + rowHeight / 2;
    } else {
        int gap = (height - rowHeight * 3) / 4;
        y0 = top + gap + rowHeight / 2;
        y1 = top + gap * 2 + rowHeight + rowHeight / 2;
        y2 = top + gap * 3 + rowHeight * 2 + rowHeight / 2;
    }
    int half = first->Height() / 2;
    first->SetY(y0 - half);
    second->SetY(y1 - half);
    third->SetY(y2 - half);
    half = self->items[3].Height() / 2;
    self->items[3].SetY(y0 - half);
    self->items[4].SetY(y1 - half);
    self->items[5].SetY(y2 - half);
    Label *label = &self->labels[0];
    half = (short)(label->pane->bottom - label->pane->y) / 2;
    label->text->y = y0 - half;
    self->labels[1].text->y = y1 - half;
    self->labels[2].text->y = y2 - half;
    FUN_00108dac(self->root);
    self->hasChoice[0] = 0;
    self->hasChoice[1] = 0;
    self->hasChoice[2] = 0;
    self->hasChoice[3] = 0;
    self->hasChoice[0] = FUN_0017c0b0(FUN_00177e98());
    self->hasChoice[1] = FUN_0017c15c(FUN_00177e98());
    self->hasChoice[2] = FUN_0017c208(FUN_00177e98());
    self->hasChoice[3] = self->hasChoice[2];
}
