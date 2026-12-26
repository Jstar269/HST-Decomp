/* HSTMATCH module=EBOOT.BIN start=0x00112ed8 end=0x00113194 symbol=FUN_00112ed8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Write a number into one row of a table of digit sprites and lay the digits out from left to right; compare
   number_digits_layout_0010f5d4.cpp. */
struct Digit {
    int unk00;
    short x0, y0, x1, y1;
    short unk0c;
    unsigned short flags;
    char pad10[0x24 - 0x10];
    int frame;                /* 0x24 */
    int shownFrame;           /* 0x28 */
};

struct Pane {
    char pad00[0x10];
    Digit **items;            /* 0x10 */
};

struct NumberTable {
    Pane *pane;               /* 0x00 */
    int first;                /* 0x04 */
    int digits;               /* 0x08 */
    int unk0c;
    int firstFrame[15];       /* 0x10 */
    unsigned char blankLead[15];   /* 0x4c */
    signed char widen[15];    /* 0x5b */
    signed char heighten[15]; /* 0x6a */
};

extern int DAT_002c114c[];            /* powers of ten */
extern int DAT_002d9360;       /* smallest value shown */
extern "C" float fabsf(float);
extern "C" float FUN_0000bd2c(float);         /* floorf */
extern "C" void FUN_000ffb3c(Digit *, bool hidden);
extern "C" void FUN_000ffca4(Digit *);

/* the bounds are references: the lowest value is read again where it is used */
static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }
static inline int DigitAt(const int &v, int k)
{
    return (v % DAT_002c114c[k]) / DAT_002c114c[k - 1];
}

extern "C" void FUN_00112ed8(NumberTable *self, int row, float number)
{
    int a = (int)FUN_0000bd2c(0.001f + fabsf(number));
    int count = self->digits;
    int first = self->first + row * count;
    Digit **it = self->pane->items;
    short x = it[first]->x0;
    short y = it[first]->y0;
    int hi;
    if (count >= 9)
        hi = 999999999;
    else
        hi = DAT_002c114c[count] - 1;
    int v = Clamp(a, DAT_002d9360, hi);
    unsigned char lz = self->blankLead[row];
    for (int i = 0; i < count; i++) {
        if (i == count - 1)
            lz = 0;
        int d = DigitAt(v, count - i);
        const bool hidden = d == 0 && lz;
        const int k = first + i;
        FUN_000ffb3c(it[k], hidden);
        int frame = self->firstFrame[row] + d;
        Digit *e = self->pane->items[k];
        e->frame = frame;
        e->shownFrame = frame;
        FUN_000ffca4(self->pane->items[k]);
        e = self->pane->items[k];
        e->x0 += x;
        e->x1 += x;
        e = self->pane->items[k];
        short dy = y - e->y0;
        e->y0 = y;
        e->y1 += dy;
        self->pane->items[k]->x1 += self->widen[row];
        self->pane->items[k]->y1 += self->heighten[row];
        it = self->pane->items;
        x = it[k]->x1;
        if (d != 0)
            lz = 0;
    }
}
