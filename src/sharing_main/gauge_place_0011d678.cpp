/* HSTMATCH module=hstp_trans_main.prx start=0x0011d678 end=0x0011d7f8 symbol=FUN_0011d678 lang=c++ helpers=FUN_00110f4c@0x00110f4c-0x00110f78 */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from an earlier draft (lane agy1224p1, after src/eboot/gauge_place_0011343c.cpp), with the sprite check in the accessor; exact match verified; names and types await human review. */
/* Debug form of src/eboot/gauge_place_0011343c.cpp: places a gauge, draws its bar at x, y with at least the smallest
   width, moves its end sprite and starts the fill. */
#pragma inline_depth(8)

#define END_SPRITE_OFFSET 19
#define FIRST_END_SPRITE 6

/* A sprite of the layout. */
struct Sprite {
    short unk00;
    short unk02;
    short x0, y0, x1, y1;                    /* 0x04 */

    short Width() const { return x1 - x0; }
    void SetX(short v)
    {
        short d = v - x0;
        x0 = v;
        x1 += d;
    }
    void SetY(short v)
    {
        short d = v - y0;
        y0 = v;
        y1 += d;
    }
    void Move(short nx, short ny)
    {
        SetX(nx);
        SetY(ny);
    }
};

struct SpriteTable {
    char pad00[0x10];
    Sprite **sprite;                         /* 0x10 */
    int num;                                 /* 0x14 */
};

struct SpriteSet {
    SpriteTable *table;                      /* 0x00 */

    int GetSpriteNum() const { return table->num; }
    Sprite *At(int sprite_index) const { return table->sprite[sprite_index]; }
    Sprite *GetSprite(int sprite_index) const;
};

struct Gauge {
    SpriteSet *sprites;                      /* 0x00 */
    int bar;                                 /* 0x04 */
    int unk08;
    int index;                               /* 0x0c */
    int width;                               /* 0x10 */
    int unk14;
    int unk18;
};

extern "C" {
extern const int DAT_003801b0;               /* smallest width of a gauge */
extern const char DAT_002d1384[];            /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002d1350[];            /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];            /* "sprite.h" */
static void FUN_00110f4c(...) {}             /* the debug print */
void FUN_0011beec(SpriteSet *sprites, int x, int y, int width, int arg, unsigned int colour, int index, int kind);
void FUN_0011cde0(int bar, int index, int columns, int rows);
}

/* The sprite of a number, checked. */
inline Sprite *SpriteSet::GetSprite(int sprite_index) const
{
    if (!(sprite_index >= 0 && sprite_index < GetSpriteNum())) {
        FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014);
        for (;;) {}
    }
    return At(sprite_index);
}

static inline int Max(int a, const int &b) { return a < b ? b : a; }

/* Puts the end sprite behind the gauge's last cell. */
static inline void MoveEnd(Gauge *self, int i, short x, short y)
{
    short nx = x + self->width - self->sprites->At(i)->Width() * 6;

    self->sprites->GetSprite(i)->Move(nx, y + END_SPRITE_OFFSET);
}

extern "C" void FUN_0011d678(Gauge *self, int index, int x, int y, short width)
{
    self->index = index;
    int i = self->index;
    self->width = (short)Max(width, DAT_003801b0);
    FUN_0011beec(self->sprites, x, y, self->width, 0, 0x80808080, i, 3);
    int slot = i + FIRST_END_SPRITE;
    MoveEnd(self, slot, x, y);
    FUN_0011cde0(self->bar, slot, 3, 1);
    self->unk14 = 0;
    self->unk18 = 0;
}
