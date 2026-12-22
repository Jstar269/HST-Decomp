/* HSTMATCH module=EBOOT.BIN start=0x001135c0 end=0x00113a70 symbol=FUN_001135c0 lang=c++ */
#pragma exceptions off

struct Sprite {
    char pad0[4];
    short x0;
    short y0;
    short x1;
    short y1;
    char pad1[2];
    unsigned short flags;
};

struct SpriteBlock {
    char pad[0x10];
    Sprite **spr;
};

struct SpriteHost {
    SpriteBlock *blk;
};

struct Meter {
    SpriteHost *host;
    int *sink;
    int pad8;
    int idx;
    int width;
    float cur;
    float target;
    float lo;
    float hi;
};

extern "C" {
extern volatile float DAT_002d9368;
extern volatile float DAT_002d936c;
void FUN_000ffb3c(Sprite *, int);
void FUN_00112ed8(float, int *, int);
}

static inline Sprite *S(Meter *m, int off)
{
    return *(Sprite **)((char *)m->host->blk->spr + off);
}

static inline void SetX(Sprite *p, short x)
{
    short o = p->x0;
    p->x0 = x;
    p->x1 = p->x1 + (x - o);
}

static inline void SetY(Sprite *p, short y)
{
    short o = p->y0;
    p->y0 = y;
    p->y1 = p->y1 + (y - o);
}

extern "C" void FUN_001135c0(Meter *self)
{
    int idx = self->idx;
    int o0 = idx * 4;
    if ((S(self, o0)->flags & 3) == 0) {
        self->cur = self->cur + (self->target - self->cur) * 0.16f;
        float t = 0.0f;
        if (self->hi - self->lo > 0.0f) {
            float r = self->cur / (self->hi - self->lo) + 0.0005f;
            t = DAT_002d9368;
            if (!(r < DAT_002d9368)) {
                t = DAT_002d936c;
                if (!(r > DAT_002d936c))
                    t = r;
            }
        }
        int o5 = (idx + 5) * 4;
        int o3 = (idx + 3) * 4;
        Sprite *c = S(self, o5);
        Sprite *b = S(self, o3);
        int v = (int)((float)self->width * t) - 16;
        int w = (short)(b->x1 - b->x0) + (short)(c->x1 - c->x0);
        if (w <= v)
            w = v;
        if (t < 0.001f) {
            FUN_000ffb3c(b, 1);
            FUN_000ffb3c(S(self, (idx + 4) * 4), 1);
            FUN_000ffb3c(S(self, o5), 1);
        } else {
            int o4 = (idx + 4) * 4;
            FUN_000ffb3c(b, 0);
            FUN_000ffb3c(S(self, o4), 0);
            FUN_000ffb3c(S(self, o5), 0);
            Sprite *a = S(self, o0);
            Sprite *bb = S(self, o3);
            short ny = a->y0 + 8;
            short ox = bb->x0;
            short nx = a->x0 + 8;
            bb->x0 = nx;
            bb->x1 = bb->x1 + (nx - ox);
            short oy = bb->y0;
            bb->y0 = ny;
            bb->y1 = bb->y1 + (ny - oy);
            bb = S(self, o3);
            Sprite *cc = S(self, o5);
            short y = bb->y0;
            short ocx = cc->x0;
            short ncx = (short)w + bb->x0 - (short)(cc->x1 - cc->x0);
            cc->x0 = ncx;
            cc->x1 = cc->x1 + (ncx - ocx);
            short ocy = cc->y0;
            cc->y0 = y;
            cc->y1 = cc->y1 + (y - ocy);
            S(self, o4)->x0 = S(self, o3)->x1;
            S(self, o4)->y0 = S(self, o3)->y0;
            S(self, o4)->x1 = S(self, o5)->x0;
            S(self, o4)->y1 = S(self, o5)->y1;
        }
        FUN_00112ed8(100.0f * t, self->sink, 0);
        Sprite *d = S(self, (idx + 8) * 4);
        Sprite *e = S(self, (idx + 9) * 4);
        int h = (short)(d->y1 - d->y0) - (short)(e->y1 - e->y0);
        short ox = e->x0;
        short ny = d->y0 + (short)(h / 2);
        short dx = d->x1;
        e->x0 = dx;
        e->x1 = e->x1 + (dx - ox);
        short oy = e->y0;
        e->y0 = ny;
        e->y1 = e->y1 + (ny - oy);
        e = S(self, (idx + 9) * 4);
        e->x0 = e->x0 + 4;
        e->x1 = e->x1 + 4;
    }
}
// NEAR (lane hst-pkg-near-c; typed rewrite of wip/draft_001135c0.c): 293/300 words, 250 positional differences (shifted
// regions; the frame, prologue and the sprite-chain loads match). Typed Sprite/SpriteBlock/SpriteHost/Meter; sprites are read by
// byte offset (`S(self, (idx + 5) * 4)`) with o0/o5/o3 as named locals, which is what keeps (idx+5)*4 and (idx+3)*4 in s3/s2 as in
// retail; DAT_002d9368/936c are `volatile float` (retail loads each twice); the `0.0f < hi - lo` test is written `hi - lo > 0.0f`
// and the clamp as `!(r < lo) ... !(r > hi)` to get c.ngt/bc1tl.
// Remaining: retail colours idx=s4, o5=s3, o3=s2, w=s1 (ours idx=s3, o5=s2, o3=s1, w=s4); retail's `if (w <= v) w = v` is
// `slt/beqzl/move` without the interleaved lui; the three bc1 forms after `t = DAT` still differ. Ruled out: declaring w before
// idx / before o5 / after o3 (identical output), computing v after w, ternary for the max (292).
// Ace: `cur += (target - cur) * 0.16f` is a per-update ease (at 60/s the factor becomes 1 - sqrt(1 - 0.16) = about 0.083);
// `0.0005f` is a bias, not a rate.
// near miss from lane hst-pkg-near-c (unreviewed)
