/* HSTMATCH module=hstp_trans_main.prx start=0x00193b8c end=0x00196af0 symbol=FUN_00193b8c lang=c++ data=0x003880a0 */
/* Reconstruction by an AI agent: port of dressup_chip_setup_00187440.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Dress-up page of the character select screen: builds the six chip layers (the two plates, the owned head parts, body
   parts and accessories, and the frame on top), loads the picture of every owned item, and lays all chips out in rows
   of four with the pitch that the layout file gives. */
/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off
#pragma inline_depth(8)
#define HST_SHARING_MAIN
#include "hst/chrsel_page.h"
#include "hst/list_host.h"

struct Tag {};

struct ChipLayer;
struct LayerList {
    ChipLayer **data;
    unsigned size;
    unsigned cap;
    ChipLayer *&at(unsigned i) { return data[i]; }
    ChipLayer *&back() { return at(size - 1); }
};

struct SpriteList {
    PageSprite **data;
    unsigned size;
    unsigned cap;
    PageSprite *&operator[](unsigned i) { return data[i]; }
};

struct ChipLayer {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void SetPriority(float);
    virtual void d7();
    virtual void SetClip(int, int, int, int, int);
    char pad04[0x10 - 4];
    SpriteList sprites;     /* 0x10 */
    char pad1c[0x74 - 0x1c];
    int index;              /* 0x74 */
    char pad78[0xd4 - 0x78];
    int stepX;              /* 0xd4 */
    int stepY;              /* 0xd8 */
    int width;              /* 0xdc */
    int height;             /* 0xe0 */
    int left;               /* 0xe4 */
    int top;                /* 0xe8 */
    char padec[0x104 - 0xec];
    int count;              /* 0x104 */
};

struct NameList {
    char **data;
    int size;
    char *&operator[](unsigned i) { return data[i]; }
};

/* Layout with its named nodes. */
struct PageLayout {
    int unk00;
    LayerList layers;       /* 0x04 */
    LayerList drawn;        /* 0x10 */
    char pad1c[0x34 - 0x1c];
    NameList names;         /* 0x34 */
};

/* One picture to create: file, part, place, width and colour. */
struct DrawEntry {
    int frame;
    int part;
    short x;
    short y;
    short w;
    unsigned color;
};

struct SpriteName {
    const char *file;
    const char *base;
};

enum PartKind {
    KIND_CHARACTER,
    KIND_HEAD,
    KIND_BODY,
    KIND_ACCESSORY,
    PART_KINDS = 6
};

enum {
    CHIP_COLUMNS = 4,
    CHIP_MIN = 12,
    ITEM_MAX = 512,
    ACCESSORY_PAGE = 64,
    CHIP_SPACING = 10,
    CHIP_WIDTH = 16,
    CHIP_COLOR = 0x80808080
};

struct DrawData;
extern DrawData DAT_003b7ebc;
extern char DAT_00387f64[];
extern char DAT_00387f74[];
extern char DAT_00387f84[];

extern "C" {
ListHost *FUN_00177e98();
int FUN_00185adc(ListHost *, int);
int FUN_0018593c(ListHost *, int, int);
int FUN_00014934(const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
void FUN_0020de38();
void FUN_0001c5f4(DrawData *, const char *);
void FUN_0001c73c(DrawData *);
void FUN_00193a54(ChrSelPage *);
void *FUN_00109304(PageLayout *, const char *, int);
void FUN_001066f0(ChipLayer *, void *);
void FUN_00106f68(ChipLayer *, DrawEntry *, int);
void FUN_00106b90(ChipLayer *, const char *, SpriteName *, int, int);
void FUN_0010d16c(LayerList *, ChipLayer **, Tag);
void FUN_00227bb4(int *, int *, int);
void FUN_00227d2c(int *, int *, int);
void *FUN_000114c0(void *, int, unsigned);
}

static inline void Append(LayerList &list, ChipLayer *&layer, Tag)
{
    if (list.size < list.cap) {
        list.size++;
        list.back() = layer;
    } else {
        FUN_0010d16c(&list, &layer, Tag());
    }
}

static inline void PushBack(LayerList &list, ChipLayer *&layer)
{
    Append(list, layer, Tag());
}

static inline void AddLayer(PageLayout *layout, ChipLayer *layer)
{
    layer->index = layout->layers.size;
    PushBack(layout->layers, layer);
    PushBack(layout->drawn, layer);
}

static inline PageChip *NewChips(unsigned count)
{
    return new PageChip[count];
}

static inline void TakeSprites(PageChip *&chips, ChipLayer *layer, int count)
{
    chips = NewChips(count);
    for (int i = 0; i < count; i++) {
        PageSprite *sprite = layer->sprites[i];
        chips[i].sprite = sprite;
        chips[i].part = sprite->part;
    }
}

static inline short Width(const PageSprite *sprite)
{
    return sprite->x1 - sprite->x0;
}

static inline short Height(const PageSprite *sprite)
{
    return sprite->y1 - sprite->y0;
}

static inline void Place(ChipLayer *layer, int width, int height, int left, int top, int stepX, int stepY)
{
    layer->width = width;
    layer->height = height;
    layer->left = left;
    layer->top = top;
    layer->stepX = stepX;
    layer->stepY = stepY;
}

static inline void SetClip(ChipLayer *layer, const PageSprite *area)
{
    layer->SetClip(0, area->x0, area->y0, area->x1, area->y1);
}

extern "C" void FUN_00193b8c(ChrSelPage *self)
{
    int most = 0;
    int counts[PART_KINDS] = { 0 };
    char paths[ITEM_MAX][256];
    char names[ITEM_MAX][128];
    char *files[ITEM_MAX];

    for (int i = 0; i < PART_KINDS; i++) {
        int count = FUN_00185adc(FUN_00177e98(), i);
        counts[i] = count;
        if (most < count) {
            most = count;
        }
    }
    if (most % CHIP_COLUMNS > 0) {
        most += CHIP_COLUMNS - most % CHIP_COLUMNS;
    }
    if (most < CHIP_MIN) {
        most = CHIP_MIN;
    }
    self->plateLayer->count = most;
    self->shadeLayer->count = most;
    self->headLayer->count = counts[KIND_HEAD];
    self->bodyLayer->count = counts[KIND_BODY];
    self->accessoryLayer->count = counts[KIND_ACCESSORY];
    self->frameLayer->count = most;

    int frame = -1;
    int nameCount = self->dressLayout->names.size;
    for (int i = 0; i < nameCount; i++) {
        if (FUN_00014934(self->dressLayout->names[i], "dressup_chip00") == 0) {
            frame = i;
            break;
        }
    }
    FUN_0020de38();
    FUN_0001c5f4(&DAT_003b7ebc, "menu/chrsel_060_parts.xb");
    FUN_00193a54(self);

    {
        SpriteSlot *slot = &self->dressSprites[DRESS_CHIP];
        DrawEntry *entries = new DrawEntry[most];
        for (int i = 0; i < most; i++) {
            entries[i].frame = frame;
            entries[i].part = slot->sprite->part;
            entries[i].x = i * CHIP_SPACING;
            entries[i].y = 0;
            entries[i].w = CHIP_WIDTH;
            entries[i].color = CHIP_COLOR;
        }
        FUN_001066f0(self->plateLayer, FUN_00109304(self->dressLayout, "ROOT", 0));
        FUN_00106f68(self->plateLayer, entries, most);
        AddLayer(self->dressLayout, self->plateLayer);
        self->plateLayer->SetPriority(2200.0f);
        delete[] entries;
    }
    {
        SpriteSlot *slot = &self->dressSprites[DRESS_SHADE];
        DrawEntry *entries = new DrawEntry[most];
        for (int i = 0; i < most; i++) {
            entries[i].frame = frame;
            entries[i].part = slot->sprite->part;
            entries[i].x = i * CHIP_SPACING;
            entries[i].y = 0;
            entries[i].w = CHIP_WIDTH;
            entries[i].color = CHIP_COLOR;
        }
        FUN_001066f0(self->shadeLayer, FUN_00109304(self->dressLayout, "ROOT", 0));
        FUN_00106f68(self->shadeLayer, entries, most);
        AddLayer(self->dressLayout, self->shadeLayer);
        self->shadeLayer->SetPriority(2220.0f);
        delete[] entries;
    }
    {
        SpriteSlot *slot = &self->dressSprites[DRESS_FRAME];
        DrawEntry *entries = new DrawEntry[most];
        for (int i = 0; i < most; i++) {
            entries[i].frame = frame;
            entries[i].part = slot->sprite->part + 1;
            entries[i].x = i * CHIP_SPACING;
            entries[i].y = 0;
            entries[i].w = CHIP_WIDTH;
            entries[i].color = CHIP_COLOR;
        }
        FUN_001066f0(self->frameLayer, FUN_00109304(self->dressLayout, "ROOT", 0));
        FUN_00106f68(self->frameLayer, entries, most);
        AddLayer(self->dressLayout, self->frameLayer);
        self->frameLayer->SetPriority(2220.0f);
        delete[] entries;
    }

    {
        PartKind kind = KIND_HEAD;
        DrawEntry *chips = new DrawEntry[counts[kind]];
        SpriteName *pictures = new SpriteName[counts[kind]];
        char base[] = "info_n_head00";
        for (int i = 0; i < counts[kind]; i++) {
            int id = FUN_0018593c(FUN_00177e98(), KIND_HEAD, i);
            chips[i].frame = i;
            chips[i].x = i * CHIP_SPACING;
            chips[i].y = 0;
            chips[i].w = CHIP_WIDTH;
            chips[i].color = CHIP_COLOR;
            int group = 0;
            int index = 0;
            FUN_00227bb4(&group, &index, id);
            chips[i].part = index;
            FUN_000143b0(names[i], DAT_00387f64, group);
            FUN_000143b0(paths[i], "data/menu/menu_common/%s", names[i]);
            pictures[i].base = base;
            pictures[i].file = names[i];
            files[i] = paths[i];
        }
        FUN_00106b90(self->headLayer, files[0], pictures, counts[kind], 0);
        FUN_00106f68(self->headLayer, chips, counts[kind]);
        AddLayer(self->dressLayout, self->headLayer);
        self->headLayer->SetPriority(2210.0f);
        delete[] chips;
        delete[] pictures;
    }
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0001c5f4(&DAT_003b7ebc, "menu/chrsel_065_parts.xb");
    {
        PartKind kind = KIND_BODY;
        DrawEntry *chips = new DrawEntry[counts[kind]];
        SpriteName *pictures = new SpriteName[counts[kind]];
        char base[] = "info_n_body00";
        for (int i = 0; i < counts[kind]; i++) {
            int id = FUN_0018593c(FUN_00177e98(), KIND_BODY, i);
            chips[i].frame = i;
            chips[i].x = i * CHIP_SPACING;
            chips[i].y = 0;
            chips[i].w = CHIP_WIDTH;
            chips[i].color = CHIP_COLOR;
            int group = 0;
            int index = 0;
            FUN_00227d2c(&group, &index, id);
            chips[i].part = index;
            FUN_000143b0(names[i], DAT_00387f74, group);
            FUN_000143b0(paths[i], "data/menu/menu_common/%s", names[i]);
            pictures[i].base = base;
            pictures[i].file = names[i];
            files[i] = paths[i];
        }
        FUN_00106b90(self->bodyLayer, files[0], pictures, counts[kind], 0);
        FUN_00106f68(self->bodyLayer, chips, counts[kind]);
        AddLayer(self->dressLayout, self->bodyLayer);
        self->bodyLayer->SetPriority(2210.0f);
        delete[] chips;
        delete[] pictures;
    }
    {
        PartKind kind = KIND_ACCESSORY;
        DrawEntry *chips = new DrawEntry[counts[kind]];
        SpriteName *pictures = new SpriteName[counts[kind]];
        char base[] = "info_acce00";
        for (int i = 0; i < counts[kind]; i++) {
            int id = FUN_0018593c(FUN_00177e98(), KIND_ACCESSORY, i);
            chips[i].frame = i;
            chips[i].x = i * CHIP_SPACING;
            chips[i].y = 0;
            chips[i].w = CHIP_WIDTH;
            chips[i].color = CHIP_COLOR;
            if (id >= 300 && id < 400) {
                chips[i].part = id - 300;
                FUN_000143b0(names[i], "info_acce03");
            } else if (id >= 400 && id < 500) {
                chips[i].part = id - 400;
                FUN_000143b0(names[i], "info_acce04");
            } else if (id >= 500 && id < 600) {
                chips[i].part = id - 500;
                FUN_000143b0(names[i], "info_acce05");
            } else if (id >= 600 && id < 700) {
                chips[i].part = id - 600;
                FUN_000143b0(names[i], "info_acce06");
            } else {
                chips[i].part = id % ACCESSORY_PAGE;
                FUN_000143b0(names[i], DAT_00387f84, id / ACCESSORY_PAGE);
            }
            FUN_000143b0(paths[i], "data/menu/menu_common/%s", names[i]);
            pictures[i].base = base;
            pictures[i].file = names[i];
            files[i] = paths[i];
        }
        FUN_00106b90(self->accessoryLayer, files[0], pictures, counts[kind], 0);
        FUN_00106f68(self->accessoryLayer, chips, counts[kind]);
        AddLayer(self->dressLayout, self->accessoryLayer);
        self->accessoryLayer->SetPriority(2210.0f);
        delete[] chips;
        delete[] pictures;
    }
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_0020de38();

    TakeSprites(self->plates, self->plateLayer, most);
    TakeSprites(self->shades, self->shadeLayer, most);
    self->chipCount = most;
    TakeSprites(self->frames, self->frameLayer, most);

    int headCount = counts[KIND_HEAD];
    ChipLayer *layer = self->headLayer;
    self->heads = new PageChip[headCount];
    self->headsBefore = new PageChip[headCount];
    FUN_000114c0(self->headsBefore, 0, headCount * sizeof(PageChip));
    for (int i = 0; i < headCount; i++) {
        PageSprite *sprite = layer->sprites[i];
        self->heads[i].sprite = sprite;
        self->heads[i].part = sprite->part;
    }
    int bodyCount = counts[KIND_BODY];
    layer = self->bodyLayer;
    self->bodies = new PageChip[bodyCount];
    self->bodiesBefore = new PageChip[bodyCount];
    FUN_000114c0(self->bodiesBefore, 0, bodyCount * sizeof(PageChip));
    for (int i = 0; i < bodyCount; i++) {
        PageSprite *sprite = layer->sprites[i];
        self->bodies[i].sprite = sprite;
        self->bodies[i].part = sprite->part;
    }
    TakeSprites(self->accessories, self->accessoryLayer, counts[KIND_ACCESSORY]);

    SpriteSlot *chip = &self->dressSprites[DRESS_CHIP];
    int width = Width(chip->sprite);
    int height = Height(chip->sprite);
    int stepX = self->dressSprites[DRESS_CHIP_RIGHT].sprite->x0 - chip->sprite->x0;
    int stepY = self->dressSprites[DRESS_CHIP_BELOW].sprite->y0 - chip->sprite->y0;
    SpriteSlot *clip = &self->dressSprites[DRESS_CLIP];
    for (int i = 0; i < most; i++) {
        PageChip *plate = &self->plates[i];
        plate->x = i % CHIP_COLUMNS * stepX;
        plate->y = i / CHIP_COLUMNS * stepY;
        plate->part = chip->sprite->part;
    }
    Place(self->plateLayer, width, height, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
    SetClip(self->plateLayer, clip->sprite);
    {
        SpriteSlot *slot = &self->dressSprites[DRESS_SHADE];
        int w = Width(slot->sprite);
        int h = Height(slot->sprite);
        for (int i = 0; i < most; i++) {
            PageChip *plate = &self->shades[i];
            plate->x = i % CHIP_COLUMNS * stepX;
            plate->y = i / CHIP_COLUMNS * stepY;
            plate->part = slot->sprite->part;
        }
        Place(self->shadeLayer, w, h, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
        SetClip(self->shadeLayer, clip->sprite);
    }
    {
        SpriteSlot *slot = &self->dressSprites[DRESS_FRAME];
        int w = Width(slot->sprite);
        int h = Height(slot->sprite);
        for (int i = 0; i < most; i++) {
            PageChip *plate = &self->frames[i];
            plate->x = i % CHIP_COLUMNS * stepX;
            plate->y = i / CHIP_COLUMNS * stepY;
            plate->part = slot->sprite->part + 1;
        }
        Place(self->frameLayer, w, h, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
        SetClip(self->frameLayer, clip->sprite);
    }
    for (int i = 0; i < counts[KIND_HEAD]; i++) {
        PageChip *plate = &self->heads[i];
        plate->x = i % CHIP_COLUMNS * stepX;
        plate->y = i / CHIP_COLUMNS * stepY;
        plate->part = 0;
    }
    Place(self->headLayer, width, height, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
    SetClip(self->headLayer, clip->sprite);
    for (int i = 0; i < counts[KIND_BODY]; i++) {
        PageChip *plate = &self->bodies[i];
        plate->x = i % CHIP_COLUMNS * stepX;
        plate->y = i / CHIP_COLUMNS * stepY;
        plate->part = 0;
    }
    Place(self->bodyLayer, width, height, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
    SetClip(self->bodyLayer, clip->sprite);
    for (int i = 0; i < counts[KIND_ACCESSORY]; i++) {
        PageChip *plate = &self->accessories[i];
        plate->x = i % CHIP_COLUMNS * stepX;
        plate->y = i / CHIP_COLUMNS * stepY;
        plate->part = 0;
    }
    Place(self->accessoryLayer, width, height, chip->sprite->x0, chip->sprite->y0, stepX, stepY);
    SetClip(self->accessoryLayer, clip->sprite);
}
