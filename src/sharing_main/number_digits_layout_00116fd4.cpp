/* HSTMATCH module=hstp_trans_main.prx start=0x00116fd4 end=0x001177b4 symbol=FUN_00116fd4 lang=c++ */
/* Reconstruction by an AI agent: port of number_digits_layout_0010f5d4.cpp from the other module, corrected by an AI agent (Claude Code, claude-opus-5-6): the number is clamped by an ordinary Clamp, no volatile; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
extern "C" {
void FUN_00110f4c(const char *, ...);
extern const char DAT_002d1384[];       /* "assertion ..." */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* file name */
}
#define HST_ASSERT(cond, line) \
    do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, line); for (;;) {} } } while (0)

struct Digit {
    int pad0;
    short x0, y0, x1, y1;
    short padc;
    unsigned short flags;
    char pad10[0x14];
    int v24;
    int v28;
};
struct Number {
    char pad0[0x10];
    Digit **items;
    int count;
    char pad18[0xfc - 0x18];
    int base;
    int w;
    int h;
    int gap;
    int width;
    int pad110;
    bool lead;
    char pad115[3];
    int align;
    char pad11c[8];
    int value;
    void Check(int sprite_index) const { HST_ASSERT(sprite_index >= 0 && sprite_index < count, 1014); }
    Digit *GetSprite(int sprite_index) const
    {
        HST_ASSERT(sprite_index >= 0 && sprite_index < count, 1014);
        return items[sprite_index];
    }
};
extern int DAT_002d152c[];
extern int DAT_0038000c;     /* lowest number shown */
extern "C" float fabsf(float);
extern "C" void FUN_00105470(Digit *, bool);
extern "C" void FUN_001055d8(Digit *);

static inline int DigitAt(const int &v, int k)
{
    return (v % DAT_002d152c[k]) / DAT_002d152c[k - 1];
}
static inline int Clamp(const int &value, const int &low, const int &high)
{
    return value < low ? low : (high < value ? high : value);
}

extern "C" void FUN_00116fd4(Number *o, int n)
{
    int first = -1;
    int cnt = 0;
    int off = o->gap / 2;
    bool neg = (float)n < 0.0f;
    int a = (int)fabsf((float)n);
    int count = o->count;
    int hi;
    if (count >= 10)
        hi = 0x7fffffff;
    else
        hi = DAT_002d152c[count] - 1;
    int v = Clamp(a, DAT_0038000c, hi);
    int i;
    if (neg) {
        for (i = 0; i < count; i++) {
            FUN_00105470(o->GetSprite(i), i < count - 3);
            int val = o->value;
            Digit *e = o->GetSprite(i);
            e->v24 = val;
            e->v28 = val;
            if (!(o->GetSprite(i)->flags & 3)) {
                if (first < 0)
                    first = i;
                cnt++;
                FUN_001055d8(o->GetSprite(i));
                off += o->w + o->gap;
            }
        }
    } else {
        bool lz = o->lead;
        for (i = 0; i < count; i++) {
            if (i == count - 1)
                lz = 0;
            int d = DigitAt(v, count - i);
            FUN_00105470(o->GetSprite(i), d == 0 && lz);
            int val = o->base + d;
            Digit *e = o->GetSprite(i);
            e->v24 = val;
            e->v28 = val;
            if (!(o->GetSprite(i)->flags & 3)) {
                if (first < 0)
                    first = i;
                cnt++;
                FUN_001055d8(o->GetSprite(i));
                off += o->w + o->gap;
            }
            if (d != 0)
                lz = 0;
        }
    }
    int half = o->gap / 2;
    off += half;
    switch (o->align) {
    case 0:
        off = o->width - off;
        break;
    case 1:
        off = (o->width - off) / 2;
        break;
    case 2:
        off = 0;
        break;
    }
    o->Check(0);
    Digit **it = o->items;
    short x = off + it[0]->x0 + half;
    o->Check(0);
    short y = it[0]->y0;
    for (i = first; i < first + cnt; i++) {
        o->Check(i);
        Digit *p = it[i];
        p->x0 += x;
        p->x1 += x;
        Digit *e = o->GetSprite(i);
        short d = y - e->y0;
        e->y0 = y;
        e->y1 += d;
        o->GetSprite(i)->x1 = o->w + o->GetSprite(i)->x0;
        o->GetSprite(i)->y1 = o->h + o->GetSprite(i)->y0;
        o->Check(i);
        it = o->items;
        x = o->gap + it[i]->x1;
    }
}
