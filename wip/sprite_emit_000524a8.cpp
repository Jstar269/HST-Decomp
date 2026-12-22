/* HSTMATCH module=EBOOT.BIN start=0x000524a8 end=0x00052690 symbol=FUN_000524a8 lang=c++ */
/* Two-vertex GE sprite emitter: writes 17 command words at the draw list cursor (list+0x28) and advances it. VTYPE 0x80019e = through mode, 16-bit texture u,v, 8888 colour, float x,y,z. */
union Rgba {
    unsigned int abgr;
    struct {
        unsigned char r, g, b, a;
    } c;
};

/* Sprite vertex: 16-bit texture coordinates, 8888 colour, float position. */
struct SpriteVtx {
    unsigned short u, v;
    unsigned int color;
    float x, y, z;
};

/* GE words of one two-vertex sprite: base+jump over the vertex data, vertex type, base+vaddr, prim. */
struct SpriteCmd {
    unsigned int base0;
    unsigned int jump;
    SpriteVtx v[2];
    unsigned int word0c;
    unsigned int vtype;
    unsigned int base1;
    unsigned int vaddr;
    unsigned int prim;
};

struct DrawList {
    char pad00[0x28];
    SpriteCmd *cursor;
};

extern int DAT_002d0eb8;

extern "C" void FUN_000524a8(DrawList *list, Rgba color, float u0, float t0, float x0, float y0, float u1, float t1,
                             float x1, float y1, float z)
{
    SpriteCmd *p = list->cursor;
    int zi = (int)z & 0xffff;
    int a = color.c.a << 1;
    int lim = DAT_002d0eb8;
    color.c.a = (DAT_002d0eb8 < a) ? lim : a;
    p->base0 = (((((unsigned int)&p->v[1].z) >> 24) & 0xf) << 16) | 0x10000000;
    p->jump = ((unsigned int)&p->v[1].z & 0xffffff) | 0x8000000;
    SpriteVtx *v = p->v;
    v[0].u = (unsigned int)u0;
    v[0].v = (unsigned int)t0;
    v[0].color = color.abgr;
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = (float)zi;
    v[1].u = (unsigned int)u1;
    v[1].v = (unsigned int)t1;
    v[1].color = color.abgr;
    v[1].x = x1;
    v[1].y = y1;
    v[1].z = (float)zi;
    p->word0c = 0x1e000001;
    p->vtype = 0x1280019e;
    p->base1 = (((((unsigned int)v) >> 24) & 0xf) << 16) | 0x10000000;
    p->vaddr = ((unsigned int)v & 0xffffff) | 0x1000000;
    p->prim = 0x4060002;
    list->cursor = p + 1;
}
// NEAR (hstmatch 122/122 words, ~98 differ positionally; the body from the vertex stores on matches retail in structure
// and instruction count). Signature recovered from the code, not from Ghidra: (list in a0, colour by value in a1, floats
// u0,v0,x0,y0,u1,v1,x1,y1 in f12..f19, z on the stack at 0(sp) of the caller). Retail keeps `p->v` in a register (a2) and
// writes both vertices through it, so a local vertex pointer is used; the colour is a by-value union whose alpha byte is
// doubled and clamped to DAT_002d0eb8 in memory (lbu/sb 15(sp)), then stored as one word; z = (float)((int)z & 0xffff).
// Open: retail reads DAT_002d0eb8 twice (preloaded into a2 as the then-value, and again for the compare) before the
// spill of the colour; every spelling tried (ternary, if, lim local, MIN) merges the two loads into one. Retail also
// issues the z conversion later than the clamp and puts `lw cursor` in a delay slot; placements of `zi` tried: top, after
// vertex pointer, before first use (all worse than the top).
// near miss from lane hst-camera-near (unreviewed)
