/* HSTMATCH module=EBOOT.BIN start=0x00060334 end=0x00060758 symbol=FUN_00060334 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* VBlank texture animation, one step: after `interval` calls the next frame (4444 texture) is blended over the saved
   background and written into the current frame buffer, which is 5551 or 8888. AnimatedTexture is the VbTexAnim
   of include/hst/vbtexanim.h with its counters named; the two belong in one header at the next toolchain migration. */
struct AnimatedTexture {
    void *vptr;
    unsigned char active;    /* 0x04 set while the vblank handler is installed */
    int interval;            /* 0x08 calls per frame */
    int wait;                /* 0x0c calls until the next frame */
    int frame;               /* 0x10 */
    int x;                   /* 0x14 rectangle in the frame buffer */
    int y;                   /* 0x18 */
    int w;                   /* 0x1c */
    int h;                   /* 0x20 */
    int bpp;                 /* 0x24 bytes per pixel */
    int *handles;            /* 0x28 textures of the frames */
    int count;               /* 0x2c */
    int unk30;
    char *buf;               /* 0x34 copy of the rectangle */
};

#define STRIDE 512           /* pixels per frame buffer row */
#define BLEND(from, to, a) (((from) * (a) + (to) * (15 - (a))) / 15)

struct Color5551 {
    unsigned short r : 5;
    unsigned short g : 5;
    unsigned short b : 5;
    unsigned short a : 1;
};

union Color8888 {
    struct {
        unsigned char r, g, b, a;
    } part;
    unsigned word;

    Color8888 &operator=(const Color8888 &o)
    {
        word = o.word;
        return *this;
    }
};

extern "C" {
extern char DAT_00311170[];                                      /* texture table */
char *FUN_00060758();                                            /* current frame buffer */
const unsigned short *FUN_0004ffc4(void *table, int handle, int);  /* pixels of a texture */
void FUN_002b79c8();                                             /* write back the data cache */
}

extern "C" void FUN_00060334(AnimatedTexture *self)
{
    if (self->count == 0)
        return;
    if (--self->wait > 0)
        return;
    self->wait = self->interval;
    char *base = FUN_00060758();
    if (base != 0) {
        if (self->bpp == 2) {
            Color5551 *dst = (Color5551 *)(base + self->bpp * (self->x + self->y * STRIDE));
            const unsigned short *src = FUN_0004ffc4(DAT_00311170, self->handles[self->frame], 0);
            const Color5551 *back = (const Color5551 *)self->buf;
            for (int y = 0; y < self->h; y++) {
                for (int x = 0; x < self->w; x++) {
                    int texel = *src;
                    int alpha = (texel & 0xf000) >> 12;
                    Color5551 c;
                    c.r = BLEND((texel & 0xf) << 1, back->r, alpha);
                    c.g = BLEND((texel & 0xf0) >> 3, back->g, alpha);
                    c.b = BLEND((texel & 0xf00) >> 7, back->b, alpha);
                    c.a = 0;
                    *dst++ = c;
                    src++;
                    back++;
                }
                dst += STRIDE - self->w;
            }
        } else {
            Color8888 *dst = (Color8888 *)(base + self->bpp * (self->x + self->y * STRIDE));
            const unsigned short *src = FUN_0004ffc4(DAT_00311170, self->handles[self->frame], 0);
            const Color8888 *back = (const Color8888 *)self->buf;
            for (int y = 0; y < self->h; y++) {
                for (int x = 0; x < self->w; x++) {
                    int texel = *src;
                    int alpha = (texel & 0xf000) >> 12;
                    Color8888 c;
                    c.part.r = BLEND((texel & 0xf) << 4, back->part.r, alpha);
                    c.part.g = BLEND(texel & 0xf0, back->part.g, alpha);
                    c.part.b = BLEND((texel & 0xf00) >> 4, back->part.b, alpha);
                    c.part.a = 0;
                    *dst++ = c;
                    src++;
                    back++;
                }
                dst += STRIDE - self->w;
            }
        }
        FUN_002b79c8();
    }
    int count = self->count;
    if (++self->frame == count)
        self->frame = 0;
}
