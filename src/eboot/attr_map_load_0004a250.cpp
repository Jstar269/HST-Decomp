/* HSTMATCH module=EBOOT.BIN start=0x0004a250 end=0x0004ad6c symbol=FUN_0004a250 lang=c++ rodata=0x002bc2a8 data=0x002d0824 bss=0x00311156 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* collision.cpp (per the Sharing twin's assert strings): load the attribute map of a course, a 16-colour texture
   whose colours stand for ground attributes. The colours used are rounded to the ones a designer can pick and looked
   up in a fixed table; the result is the 16-entry table that coll_hit_detail_0004b25c.cpp reads. */
typedef unsigned char u8;

struct Color {
    u8 r, g, b, a;

    Color() {}
    Color(u8 red, u8 green, u8 blue, u8 alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
    operator unsigned() const { return *(const unsigned *)this; }
};

struct Entry {
    unsigned color;
    int attr;

    Entry(unsigned c, int a) : color(c), attr(a) {}
    bool Is(unsigned c) const { return c == color; }
};

struct AttrMap {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int stride;                 /* 0x08 bytes per row, two pixels per byte */
    u8 alut[16];                /* 0x0c attribute of each colour */
    u8 *pImage;                 /* 0x1c */
    int texId;                  /* 0x20 -1: the image is not from a texture */

    void Release();
};

extern "C" {
extern char DAT_00311170[];     /* the texture table */
extern bool DAT_0031136c;       /* ... and a switch in it, off while an attribute map is loaded */
extern bool DAT_00311155;       /* make an empty map when there is no texture */
extern const char DAT_002d0828[];   /* "" */
extern const char DAT_002d082c[];   /* "'%s'\n is not normal mode." */
extern const char DAT_002d0848[];   /* "'%s' ...": not a 16-colour texture (in Japanese) */
extern const char DAT_002d087c[];   /* "'%s' R %d G %d B %d ...": unknown colour (in Japanese) */
int FUN_0004f6b4(void *table, const char *name, const char *dir, int, int, int, int, int);   /* load */
void FUN_0004fe04(void *table, int texId);                                                     /* release */
const u8 *FUN_0004ffc4(void *table, int texId, int);        /* pixels */
const Color *FUN_00050044(void *table, int texId, int);     /* palette */
int FUN_0004ff14(void *table, int texId, int);              /* width */
int FUN_0004ff6c(void *table, int texId, int);              /* height */
int FUN_000500ac(void *table, int texId, int width);        /* bytes per row */
int FUN_00050148(void *table, int texId);                   /* pixel format */
int FUN_000501a8(void *table, int texId);                   /* pixel order, 0 = normal */
int FUN_000143b0(char *, const char *, ...);                /* sprintf */
void FUN_0010a6f0(const char *message, int);
void FUN_0004ad6c(const char *, ...);
void *FUN_00000a90(unsigned);                               /* new[] */
void FUN_000009e4(void *);                                  /* delete[] */
void *FUN_000114c0(void *, int, unsigned);                  /* memset */
}

/* Release build: assertions compile to nothing (the Sharing build keeps them, see the twin). */
#define HST_ASSERT(cond, text, line) ((void)0)

enum { FORMAT_T4 = 4, NO_ATTR = 255 };

template <class T> static inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }

inline void AttrMap::Release()
{
    if (texId >= 0) {
        FUN_0004fe04(DAT_00311170, texId);
        texId = -1;
        pImage = 0;
    } else if (pImage != 0) {
        FUN_000009e4(pImage);
        pImage = 0;
    }
}

extern "C" void FUN_0004a250(AttrMap *self, const char *name)
{
    HST_ASSERT(self->pImage == 0, "pImage == 0", 55);
    HST_ASSERT(self->texId < 0, "texId < 0", 56);
    const Color *palette = 0;
    const u8 *image = 0;
    int format = 0;
    DAT_0031136c = false;
    self->texId = FUN_0004f6b4(DAT_00311170, name, DAT_002d0828, 0, 0, 0, 64, 0);
    DAT_0031136c = true;
    bool loaded = self->texId >= 0;
    if (loaded) {
        image = FUN_0004ffc4(DAT_00311170, self->texId, 0);
        palette = FUN_00050044(DAT_00311170, self->texId, 0);
        self->width = FUN_0004ff14(DAT_00311170, self->texId, 0);
        self->height = FUN_0004ff6c(DAT_00311170, self->texId, 0);
        self->stride = FUN_000500ac(DAT_00311170, self->texId, self->width);
        format = FUN_00050148(DAT_00311170, self->texId);
        if (FUN_000501a8(DAT_00311170, self->texId) != 0) {
            char message[256];
            FUN_000143b0(message, DAT_002d082c, name);
            FUN_0010a6f0(message, 0);
            self->Release();
            loaded = false;
        }
    }
    if (!loaded) {
        if (DAT_00311155) {
            self->width = 2;
            self->height = 2;
            self->stride = self->width / 2;
            self->pImage = (u8 *)FUN_00000a90(self->stride * self->height);
            FUN_000114c0(self->pImage, 0, self->stride * self->height);
            self->alut[0] = 1;
        }
        return;
    }
    if (format != FORMAT_T4) {
        FUN_0004ad6c(DAT_002d0848, name);
        HST_ASSERT(false, "false", 118);
    }
    HST_ASSERT((self->width & 1) == 0, "(width & 1) == 0", 121);
    self->pImage = (u8 *)image;

    static const Entry table[] = {
        Entry(Color(0, 0, 0, 0), 0),
        Entry(Color(0, 255, 0, 128), 1),
        Entry(Color(0, 128, 0, 128), 2),
        Entry(Color(128, 255, 0, 128), 4),
        Entry(Color(255, 255, 128, 128), 5),
        Entry(Color(0, 255, 128, 128), 11),
        Entry(Color(128, 128, 128, 128), 12),
        Entry(Color(128, 0, 0, 128), 13),
        Entry(Color(0, 255, 255, 128), 14),
        Entry(Color(255, 255, 255, 128), 15),
        Entry(Color(0, 0, 0, 128), 16),
        Entry(Color(255, 255, 0, 128), 21),
        Entry(Color(0, 128, 255, 128), 22),
        Entry(Color(255, 128, 0, 128), 23),
        Entry(Color(128, 255, 255, 128), 24),
        Entry(Color(0, 128, 128, 128), 25),
        Entry(Color(255, 0, 255, 128), 26),
        Entry(Color(255, 128, 255, 128), 27),
        Entry(Color(128, 255, 128, 128), 28),
        Entry(Color(128, 192, 128, 128), 29),
        Entry(Color(128, 128, 255, 128), 31),
        Entry(Color(0, 0, 255, 128), 32),
        Entry(Color(0, 0, 128, 128), 33),
        Entry(Color(255, 0, 0, 128), 34),
        Entry(Color(255, 128, 128, 128), 41),
        Entry(Color(128, 0, 255, 128), 42),
        Entry(Color(128, 128, 0, 128), 43),
        Entry(Color(128, 0, 128, 128), 44),
        Entry(Color(255, 0, 128, 128), 45),
        Entry(Color(0, 0, 64, 128), 46),
        Entry(Color(192, 192, 0, 128), 47),
        Entry(Color(64, 64, 0, 128), 48),
        Entry(Color(128, 64, 0, 128), 49),
    };
    enum { TABLE_SIZE = sizeof(table) / sizeof(table[0]) };

    bool used[16];
    unsigned i = 0;
    do {
        used[i] = false;
    } while (++i < 16);
    for (int y = 0; y < self->height; y++) {
        for (int x = 0; x < self->width / 2; x++) {
            int pixels = self->pImage[x + y * self->stride];
            used[pixels & 0xf] = true;
            used[pixels >> 4] = true;
        }
    }
    for (unsigned i = 0; i < 16; palette++, i++) {
        if (!used[i]) {
            self->alut[i] = NO_ATTR;
            continue;
        }
        Color color;
        for (int k = 0; k < 3; k++) {
            int part = (((const u8 *)palette)[k] + 4) / 8 * 8;
            ((u8 *)&color)[k] = Min(part, 255);
        }
        if (palette->a == 0)
            color.r = color.g = color.b = color.a = 0;
        else
            color.a = 128;
        unsigned entry;
        for (entry = 0; entry < TABLE_SIZE; entry++) {
            if (table[entry].Is(color)) {
                self->alut[i] = table[entry].attr;
                break;
            }
        }
        if (entry == TABLE_SIZE) {
            FUN_0004ad6c(DAT_002d087c, name, palette->r, palette->g, palette->b);
            HST_ASSERT(false, "false", 258);
        }
    }
}
