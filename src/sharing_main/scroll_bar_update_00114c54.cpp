/* HSTMATCH module=hstp_trans_main.prx start=0x00114c54 end=0x00114f88 symbol=FUN_00114c54 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" {
void FUN_00110f4c(const char *fmt, ...);
extern const char DAT_002d1384[], DAT_002d1350[], DAT_002d1344[];
}
inline int Abs(int v) { return v < 0 ? -v : v; }
struct Sprite {
    char pad[6]; short top; char pad2[2]; short bottom;
    short Height() const { return bottom - top; }
    void SetTop(short y) { short d = y - top; top = y; bottom += d; }
    void SetTopOnly(short y) { top = y; }
    void SetBottom(short y) { bottom = y; }
};
extern "C" void FUN_00105470(Sprite *s, bool on);
struct SpriteSet {
    Sprite **items; int count;
    Sprite *Get(int i)
    {
        if (!(count > i)) {
            FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014);
            for (;;) {}
        }
        return items[i];
    }
};
struct Bar {
    virtual void v0();
    virtual void Show(int on);
    char pad[0x10 - 4]; SpriteSet sprites; char pad2[0xd0 - 0x18]; int origin; int length; int total; int page; float pos;
    void Update();
};
extern "C" void FUN_00114c54(Bar *self)
{
    if (self->total <= 0 || self->page <= 0)
        return;
    {
        float ratio;
        float step;
        if (self->total <= self->page) {
            ratio = 1.0f;
            step = 0.0f;
        } else {
            ratio = (float)self->page / (float)self->total;
            step = (float)self->length / (float)self->total;
            self->Show(0);
        }
        float top = self->origin + step * self->pos;
        int end = self->origin + self->length;
        short bottom = (short)(int)(top + self->length * ratio);
        if (Abs(bottom - end) < 2)
            bottom = (short)end;
        short upper = (short)(int)(top - self->sprites.items[2]->Height());
        self->sprites.Get(2)->SetTop(upper);
        self->sprites.Get(0)->SetTop(bottom);
        self->sprites.Get(1)->SetTopOnly((short)(int)top);
        self->sprites.Get(1)->SetBottom(bottom);
        FUN_00105470(self->sprites.Get(4), self->pos <= 0.0f);
        FUN_00105470(self->sprites.Get(3), self->pos >= self->total - self->page);
    }
}
