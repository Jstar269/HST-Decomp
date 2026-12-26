/* HSTMATCH module=hstp_trans_main.prx start=0x0004a220 end=0x0004ae24 symbol=FUN_0004a220 lang=c++ rodata=0x002cc09c data=0x00376024 bss=0x003ba496 */
/* Reconstruction by an AI agent: port of attr_map_load_0004a250.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern char DAT_003ba4b0[];     /* the texture table */
extern bool DAT_003ba6ac;       /* ... and a switch in it, off while an attribute map is loaded */
extern bool DAT_003ba495;       /* make an empty map when there is no texture */
extern const char DAT_0037607c[];   /* "" */
extern const char DAT_00376080[];   /* "'%s'\n is not normal mode." */
extern const char DAT_0037609c[];   /* "'%s' ...": not a 16-colour texture (in Japanese) */
extern const char DAT_003760ec[];   /* "'%s' R %d G %d B %d ...": unknown colour (in Japanese) */
int FUN_0004ff3c(void *table, const char *name, const char *dir, int, int, int, int, int);   /* load */
void FUN_000506b8(void *table, int texId);                                                     /* release */
const u8 *FUN_000508a0(void *table, int texId, int);        /* pixels */
const Color *FUN_00050920(void *table, int texId, int);     /* palette */
int FUN_000507f0(void *table, int texId, int);              /* width */
int FUN_00050848(void *table, int texId, int);              /* height */
int FUN_00050988(void *table, int texId, int width);        /* bytes per row */
int FUN_00050a24(void *table, int texId);                   /* pixel format */
int FUN_00050a84(void *table, int texId);                   /* pixel order, 0 = normal */
int FUN_000143b0(char *, const char *, ...);                /* sprintf */
void FUN_001104b0(const char *message, int);
void FUN_0004ae24(const char *format, ...);
void *FUN_00000a90(unsigned);                               /* new[] */
void FUN_000009e4(void *);                                  /* delete[] */
void *FUN_000114c0(void *, int, unsigned);                  /* memset */
}

extern "C" {
extern const char DAT_00376028[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376060[]; /* source file name */
extern const char DAT_00376054[]; /* "pImage == 0" */
extern const char DAT_00376070[]; /* "texId < 0" */
extern const char DAT_003760d0[]; /* "false" */
extern const char DAT_003760d8[]; /* "(width & 1) == 0" */
void FUN_0004ae24(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0004ae24(DAT_00376028, text, DAT_00376060, line); for (;;) {} } } while (0)

enum { FORMAT_T4 = 4, NO_ATTR = 255 };

template <class T> static inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }

inline void AttrMap::Release()
{
    if (texId >= 0) {
        FUN_000506b8(DAT_003ba4b0, texId);
        texId = -1;
        pImage = 0;
    } else if (pImage != 0) {
        FUN_000009e4(pImage);
        pImage = 0;
    }
}

extern "C" void FUN_0004a220(AttrMap *self, const char *name)
{
    HST_ASSERT(self->pImage == 0, DAT_00376054, 55);
    HST_ASSERT(self->texId < 0, DAT_00376070, 56);
    const Color *palette = 0;
    const u8 *image = 0;
    int format = 0;
    DAT_003ba6ac = false;
    self->texId = FUN_0004ff3c(DAT_003ba4b0, name, DAT_0037607c, 0, 0, 0, 64, 0);
    DAT_003ba6ac = true;
    bool loaded = self->texId >= 0;
    if (loaded) {
        image = FUN_000508a0(DAT_003ba4b0, self->texId, 0);
        palette = FUN_00050920(DAT_003ba4b0, self->texId, 0);
        self->width = FUN_000507f0(DAT_003ba4b0, self->texId, 0);
        self->height = FUN_00050848(DAT_003ba4b0, self->texId, 0);
        self->stride = FUN_00050988(DAT_003ba4b0, self->texId, self->width);
        format = FUN_00050a24(DAT_003ba4b0, self->texId);
        if (FUN_00050a84(DAT_003ba4b0, self->texId) != 0) {
            char message[256];
            FUN_000143b0(message, DAT_00376080, name);
            FUN_001104b0(message, 0);
            self->Release();
            loaded = false;
        }
    }
    if (!loaded) {
        if (DAT_003ba495) {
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
        FUN_0004ae24(DAT_0037609c, name);
        HST_ASSERT(false, DAT_003760d0, 118);
    }
    HST_ASSERT((self->width & 1) == 0, DAT_003760d8, 121);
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
            FUN_0004ae24(DAT_003760ec, name, palette->r, palette->g, palette->b);
            HST_ASSERT(false, DAT_003760d0, 258);
        }
    }
}
