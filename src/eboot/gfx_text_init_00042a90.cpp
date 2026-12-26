/* HSTMATCH module=EBOOT.BIN start=0x00042a90 end=0x00042bec symbol=FUN_00042a90 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_0030ff7c;
void *FUN_00044e54(void *, unsigned);
void FUN_00044eac(void *, void *);
int FUN_002b7ab8(FontLibParams *, int *error);
void FUN_00042bec(Gfx *);
void FUN_00042e04(Gfx *);
void FUN_0004315c(Gfx *, float, float, float, float, unsigned short, int);
void FUN_00044d40(Gfx *);
}

/* Opens the font library and sets the text state to its defaults. */
extern "C" void FUN_00042a90(Gfx *self)
{
    DAT_0030ff7c = 0;
    FUN_00044d40(self);
    int error;
    FontLibParams params;
    params.user = 0;
    params.fonts = 3;
    params.cache = 0;
    params.alloc = FUN_00044e54;
    params.release = FUN_00044eac;
    params.open = 0;
    params.close = 0;
    params.read = 0;
    params.seek = 0;
    params.error = 0;
    params.finish = 0;
    self->library = FUN_002b7ab8(&params, &error);
    FUN_00042bec(self);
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
    FUN_0004315c(self, 0.0f, 0.0f, 1.0f, 1.0f, 0xffff, 0);
    FUN_00042e04(self);
}
