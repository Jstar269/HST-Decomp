/* HSTMATCH module=hstp_trans_main.prx start=0x001151c4 end=0x00115ca8 symbol=FUN_001151c4 lang=c++ rodata=0x002d14e4 */
/* Reconstruction by an AI agent: port of nine_slice_layout_0010e5b8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
extern "C" {
void FUN_00110f4c(const char *, ...);
extern const char DAT_002d1384[];       /* "assertion ..." */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* file name */
}
#define HST_ASSERT(cond, line) \
    do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, line); for (;;) {} } } while (0)

struct Rect {
    char pad[4];
    short x0;
    short y0;
    short x1;
    short y1;
    short W() const { return x1 - x0; }
    short H() const { return y1 - y0; }
    void SetX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
    void SetY(short y)
    {
        short d = y - y0;
        y0 = y;
        y1 += d;
    }
    void SetPos(short x, short y)
    {
        SetX(x);
        SetY(y);
    }
};

extern "C" void FUN_00105470(void *, int);

struct Frame {
    char pad[0x10];
    Rect **parts;
    int count;
    Rect *GetSprite(int sprite_index) const
    {
        HST_ASSERT(sprite_index >= 0 && sprite_index < count, 1014);
        return parts[sprite_index];
    }
};

#pragma opt_strength_reduction off
extern "C" void FUN_001151c4(Frame *self, short x, short y, short w, short h, short l, short t, int n)
{
    for (int i = 0; i < n; ++i) {
        FUN_00105470(self->GetSprite(i), 0);
        switch (i) {
        case 0:
            self->GetSprite(0)->SetPos(x + l, y + t);
            break;
        case 1: {
            self->GetSprite(2)->SetPos(l + ((x + w) - self->parts[2]->W()), y + t);
            break;
        }
        case 2:
            self->GetSprite(1)->x0 = self->GetSprite(0)->x1;
            self->GetSprite(1)->x1 = self->GetSprite(2)->x0;
            self->GetSprite(1)->SetY(y + t);
            break;
        case 3: {
            self->GetSprite(6)->SetPos(x + l, t + ((y + h) - self->parts[6]->H()));
            break;
        }
        case 4: {
            self->GetSprite(8)->SetPos(l + ((x + w) - self->parts[8]->W()), t + ((y + h) - self->parts[8]->H()));
            break;
        }
        case 5: {
            self->GetSprite(7)->x0 = self->GetSprite(6)->x1;
            self->GetSprite(7)->x1 = self->GetSprite(8)->x0;
            self->GetSprite(7)->SetY(t + ((y + h) - self->parts[7]->H()));
            break;
        }
        case 6:
            self->GetSprite(3)->SetX(x + l);
            self->GetSprite(3)->y0 = self->GetSprite(0)->y1;
            self->GetSprite(3)->y1 = self->GetSprite(6)->y0;
            break;
        case 7: {
            self->GetSprite(5)->SetX(l + ((x + w) - self->parts[5]->W()));
            self->GetSprite(5)->y0 = self->GetSprite(2)->y1;
            self->GetSprite(5)->y1 = self->GetSprite(8)->y0;
            break;
        }
        case 8:
            self->GetSprite(4)->x0 = self->GetSprite(3)->x1;
            self->GetSprite(4)->x1 = self->GetSprite(5)->x0;
            self->GetSprite(4)->y0 = self->GetSprite(3)->y0;
            self->GetSprite(4)->y1 = self->GetSprite(5)->y1;
            break;
        }
    }
}
