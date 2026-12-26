/* HSTMATCH module=EBOOT.BIN start=0x0021bb04 end=0x0021be48 symbol=FUN_0021bb04 lang=c++ */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly: the form of src/sharing_main/item_banner_pane_ctor_0022b078.cpp for this module; exact match verified; names and types await human review. */

/* A colour or vector of four floats. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

/* The drawn sprite of a layout part. */
struct Sprite {
    char pad00[0x118];
    unsigned int color;                      /* 0x118 */
    char pad11c[4];
    Vec4 tint;                               /* 0x120 */
};

/* A part of the layout with its colour and rectangle. */
struct PanePart {
    unsigned int color;                      /* 0x00 */
    short left, top, right, bottom;          /* 0x04 */
    char pad0c[0x20 - 0x0c];
    Sprite *sprite;                          /* 0x20 */
    int handle;                              /* 0x24 */
};

/* Which layer a part comes from, its name in the layer and where its handle is stored. */
struct PaneDesc {
    int layer;
    const char *name;
    int handle;
};

enum { LAYERS = 2, PARTS = 18 };

struct Layer;
struct ItemList;

/* The banner of items in the lobby (data/menu/lobby/lobbyinpane/itembanner.lay). */
struct ItemBannerPane {
    void *vtable;                            /* 0x00 */
    char pad04[0x58];
    int unk5c;                               /* 0x5c */
    int unk60;                               /* 0x60 */
    int unk64;                               /* 0x64 */
    Layer *layer[LAYERS];                    /* 0x68 */
    PanePart *part[PARTS];                   /* 0x70 */
    int unkb8;                               /* 0xb8 */
    ItemList *list;                          /* 0xbc only with the item list */
    Sprite *cursor[1];                       /* 0xc0 sprite of the highlighted part */
    Sprite *digit[3];                        /* 0xc4 */
    int unkd0;                               /* 0xd0 */
    int unkd4;                               /* 0xd4 */
    int unkd8;                               /* 0xd8 */
    unsigned char unkdc;                     /* 0xdc */
    unsigned char hasList;                   /* 0xdd */
    char padde[2];
    int unke0;                               /* 0xe0 */
    int unke4;                               /* 0xe4 */

    /* The compiled code shows an index of another type than the loop counters. */
    void SetLayer(long index, Layer *value) { layer[index] = value; }
    void SetPart(long index, PanePart *value) { part[index] = value; }
};

extern "C" {
extern char DAT_00309784[];                  /* this pane's virtual table */
extern float DAT_002eff88;                   /* depth of the pane */
extern char DAT_002f0368[];                  /* layout file with the item list */
extern char DAT_002f0394[];                  /* layout file without it */
extern const char *DAT_002f01b4[LAYERS];     /* layer names */
extern PaneDesc DAT_002f0288[PARTS];
extern int DAT_002f0360[1];             /* the highlighted part */
void FUN_00102e38(ItemBannerPane *pane);     /* base constructor */
void FUN_00104118(ItemBannerPane *pane, const char *path, int flags);    /* loads the layout */
void FUN_00103540(float depth, ItemBannerPane *pane);
Layer *FUN_001039d8(ItemBannerPane *pane, const char *name, int flags);  /* finds a layer */
PanePart *FUN_001026b8(Layer *layer, const char *name);                  /* finds a part */
void *FUN_00000bcc(unsigned int size);       /* operator new */
ItemList *FUN_0021d7c4(void *memory);
void FUN_0021e2d4(ItemList *list, int page);
void FUN_00022498(Vec4 *result, const Vec4 *vector, float scale);
void FUN_0021ca68(ItemBannerPane *pane);
}

static inline Vec4 operator*(const Vec4 &v, float scale)
{
    Vec4 result;
    FUN_00022498(&result, &v, scale);
    return result;
}

/* Constructor: the layout with or without the item list, its layers and parts, and the highlighted part. */
extern "C" ItemBannerPane *FUN_0021bb04(ItemBannerPane *self, unsigned char hasList)
{
    FUN_00102e38(self);
    self->vtable = DAT_00309784;
    self->unkb8 = 0;
    self->list = 0;
    self->unkd0 = 0;
    self->hasList = hasList;
    if (self->hasList != 0) {
        FUN_00104118(self, DAT_002f0368, 0);
        ItemList *list = (ItemList *)FUN_00000bcc(0x210);
        if (list != 0) {
            list = FUN_0021d7c4(list);
        }
        self->list = list;
        FUN_0021e2d4(self->list, 0);
    } else {
        FUN_00104118(self, DAT_002f0394, 0);
    }
    FUN_00103540(DAT_002eff88, self);
    for (int i = 0; i < LAYERS; i++) {
        self->SetLayer(i, FUN_001039d8(self, DAT_002f01b4[i], 0));
    }
    for (int i = 0; i < PARTS; i++) {
        PaneDesc *desc = &DAT_002f0288[i];

        if (self->hasList != 0 || i < 3 || 14 < i) {
            PanePart *found = FUN_001026b8(self->layer[desc->layer], desc->name);

            self->SetPart(i, found);
            desc->handle = found->handle;
        } else {
            self->SetPart(i, 0);
        }
    }
    for (int i = 0; i < 1; i++) {
        Sprite *sprite = self->part[DAT_002f0360[i]]->sprite;

        self->cursor[i] = sprite;
        unsigned int color = self->part[DAT_002f0360[i]]->color;
        sprite->color = color;
        Vec4 vector;
        vector.x = color & 0xff;
        vector.y = (color >> 8) & 0xff;
        vector.z = (color >> 16) & 0xff;
        vector.w = (color >> 24) & 0xff;
        sprite->tint = vector * 0.008f;
    }
    if (self->hasList != 0) {
        self->digit[0] = self->part[5]->sprite;
        self->digit[1] = self->part[6]->sprite;
        self->digit[2] = self->part[7]->sprite;
    } else {
        self->digit[0] = 0;
        self->digit[1] = 0;
        self->digit[2] = 0;
    }
    if (self->hasList == 0) {
        PanePart *picture = self->part[2];

        picture->right = picture->left + 64;
        picture->bottom = picture->top + 64;
    }
    self->unk5c = 0;
    self->unk60 = 0;
    self->unk64 = -1;
    self->unkd4 = 0;
    self->unkd8 = 0;
    self->unkdc = 0;
    self->unke0 = 0;
    self->unke4 = 0;
    FUN_0021ca68(self);
    return self;
}
