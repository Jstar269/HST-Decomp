/* HSTMATCH module=hstp_trans_main.prx start=0x00042ab8 end=0x00042c40 symbol=FUN_00042ab8 lang=c++ */
/* Reconstruction by an AI agent: port of gfx_text_init_00042a90.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Size {
    int w;
    int h;
};

union Color {
    struct { unsigned char r, g, b, a; } part;
    unsigned value;
};

struct Gfx {
    char pad00000[0x68];
    unsigned color;           /* 0x00068 */
    char pad0006c[0x19074 - 0x6c];
    void *buffer;             /* 0x19074 */
    char pad19078[0x19084 - 0x19078];
    void *binder;             /* 0x19084 */
    int library;              /* 0x19088 */
    int font;                 /* 0x1908c */
    char pad19090[0x19098 - 0x19090];
    int w;                    /* 0x19098 */
    int h;                    /* 0x1909c */
    int count;                /* 0x190a0 */
    void *entries;            /* 0x190a4 */
    char pad190a8[0x190b4 - 0x190a8];
    int totalW;               /* 0x190b4 */
    int totalH;               /* 0x190b8 */
};

struct FontLibParams {
    void *user;
    int fonts;
    void *cache;
    void *(*alloc)(void *, unsigned);
    void (*release)(void *, void *);
    void *open;
    void *close;
    void *read;
    void *seek;
    void *error;
    void *finish;
};

extern "C" {
void FUN_00042c40(const char *format, ...);
extern const char DAT_00375690[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003756c4[];   /* source file name */
extern const char DAT_003756bc[];   /* "m_libID" */
extern int DAT_003b927c;
void *FUN_00044f4c(void *, unsigned);
void FUN_00044fa4(void *, void *);
int FUN_002c7858(FontLibParams *, int *error);
void FUN_00042c6c(Gfx *);
void FUN_00042ee8(Gfx *);
void FUN_00043240(Gfx *, float, float, float, float, unsigned short, int);
void FUN_00044ee4(Gfx *);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00042c40(DAT_00375690, text, DAT_003756c4, line); for (;;) {} } } while (0)

/* Opens the font library and sets the text state to its defaults. */
extern "C" void FUN_00042ab8(Gfx *self)
{
    DAT_003b927c = 0;
    FUN_00044ee4(self);
    int error;
    FontLibParams params;
    params.user = 0;
    params.fonts = 3;
    params.cache = 0;
    params.alloc = FUN_00044f4c;
    params.release = FUN_00044fa4;
    params.open = 0;
    params.close = 0;
    params.read = 0;
    params.seek = 0;
    params.error = 0;
    params.finish = 0;
    self->library = FUN_002c7858(&params, &error);
    HST_ASSERT(self->library, DAT_003756bc, 279);
    FUN_00042c6c(self);
    self->buffer = 0;
    self->binder = 0;
    self->totalW = 0;
    self->totalH = 0;
    self->count = (self->totalW / self->w) * (self->totalH / self->h);
    self->entries = 0;
    Color color;
    color.part.r = 128;
    color.part.g = 128;
    color.part.b = 128;
    color.part.a = 128;
    self->color = color.value;
    FUN_00043240(self, 0.0f, 0.0f, 1.0f, 1.0f, 0xffff, 0);
    FUN_00042ee8(self);
}
