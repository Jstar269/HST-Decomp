/* HSTMATCH module=hstp_trans_main.prx start=0x000426c0 end=0x000429c0 symbol=FUN_000426c0 lang=c++ */
/* Twin of src/eboot/text_surface_init_00042698.cpp with the Sharing module's addresses (lane p3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly, after the style of src/eboot/gfx_text_init_00042a90.cpp; exact match verified; names and types await human review. */

union Color {
    struct { unsigned char r, g, b, a; } part;
    unsigned int value;
};

/* A picture made from a TIM2 file. */
struct Picture {
    char pad00[8];
    int width;                               /* 0x08 */
    int height;                              /* 0x0c */
    char pad10[0x48 - 0x10];
};

struct Tim2FileHeader;

/* One glyph kept on the surface. */
struct GlyphSlot {
    short unk00;
    short unk02;
    int unk04;
};

struct SlotOrder {
    short unk00;
    short slot;
};

/* The font's text surface inside the text state. */
struct TextState {
    char pad00000[0x68];
    unsigned int color;                      /* 0x00068 */
    char pad0006c[0x19074 - 0x6c];
    Picture *surface;                        /* 0x19074 */
    char pad19078[0x19084 - 0x19078];
    void *pixels;                            /* 0x19084 */
    char pad19088[0x19098 - 0x19088];
    int cellWidth;                           /* 0x19098 */
    int cellHeight;                          /* 0x1909c */
    int count;                               /* 0x190a0 glyph cells on the surface */
    GlyphSlot *slot;                         /* 0x190a4 */
    SlotOrder *order;                        /* 0x190a8 */
    SlotOrder *nextOrder;                    /* 0x190ac */
    char pad190b0[0x190b4 - 0x190b0];
    int width;                               /* 0x190b4 */
    int height;                              /* 0x190b8 */
};

extern "C" {
extern char DAT_00375684[];                  /* "systfont" */
Tim2FileHeader *FUN_0004eaf8(unsigned char **image, unsigned char **clut, int imageType, int clutType, int width, int height);
void *FUN_000114c0(void *to, int value, unsigned int size);  /* memset */
Picture *FUN_00051964(Picture *memory, const char *name, Tim2FileHeader *file, int flags);
void *FUN_00051df0(Picture *picture);
void FUN_00044e2c(TextState *self, int palette);
void FUN_00043240(TextState *self, float u0, float v0, float u1, float v1, unsigned short flags, int mode);
void FUN_00042ee8(TextState *self);
void *FUN_00000a90(unsigned int size);       /* operator new[] */
GlyphSlot *FUN_000429c0(GlyphSlot *slot);    /* a glyph cell's constructor; does nothing */
/* The runtime's construction of an array of objects. */
GlyphSlot *FUN_000008d8(void *memory, GlyphSlot *(*construct)(GlyphSlot *), void *destroy, unsigned int size, int count);
}

void *operator new(unsigned int size);

enum { TIM2_RGB32 = 3, TIM2_IDTEX4 = 4 };

/* Allocates and constructs a picture. */
static inline Picture *NewPicture(const char *name, Tim2FileHeader *file)
{
    Picture *picture = (Picture *)operator new(sizeof(Picture));

    if (picture != 0) {
        picture = FUN_00051964(picture, name, file, 0);
    }
    return picture;
}

/* Makes the text surface of the given size: a 16-colour picture, its glyph cells and their order. */
extern "C" void FUN_000426c0(TextState *self, int width, int height)
{
    self->width = width;
    self->height = height;
    unsigned char *image = 0;
    unsigned char *clut = 0;
    Tim2FileHeader *file = FUN_0004eaf8(&image, &clut, TIM2_IDTEX4, TIM2_RGB32, self->width, self->height);
    FUN_000114c0(image, 0, self->width * self->height / 2);
    FUN_000114c0(clut, 0, 128);
    self->surface = NewPicture(DAT_00375684, file);
    self->pixels = FUN_00051df0(self->surface);
    self->width = self->surface->width;
    self->height = self->surface->height;
    FUN_00044e2c(self, 0);
    self->count = (self->width / self->cellWidth) * (self->height / self->cellHeight);
    self->slot = FUN_000008d8(FUN_00000a90(self->count * sizeof(GlyphSlot) + 16), FUN_000429c0, 0,
                              sizeof(GlyphSlot), self->count);
    FUN_000114c0(self->slot, 0, self->count * sizeof(GlyphSlot));
    self->order = new SlotOrder[self->count];
    self->nextOrder = new SlotOrder[self->count];
    for (int i = 0; i < self->count; i++) {
        self->order[i].unk00 = 0;
        self->order[i].slot = i;
        self->nextOrder[i].unk00 = 0;
        self->nextOrder[i].slot = i;
    }
    Color color;
    color.part.r = 128;
    color.part.g = 128;
    color.part.b = 128;
    color.part.a = 128;
    self->color = color.value;
    FUN_00043240(self, 0.0f, 0.0f, 1.0f, 1.0f, 0xffff, 0);
    FUN_00042ee8(self);
}
