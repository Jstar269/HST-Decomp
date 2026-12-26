/* Card pages of a battle list: the screen, its card records and the sprites a card is drawn with. Field names are a guess
   from the sources that use them. */
#ifndef HST_BATTLE_CARDS_H
#define HST_BATTLE_CARDS_H

struct Sprite;

#ifdef HST_SHARING_MAIN
/* The Sharing module keeps the check of the sprite index (sprite.h, line 1014). */
extern "C" void FUN_002c0090(const char *, ...);
extern "C" const char DAT_002d1384[], DAT_002d1350[], DAT_002d1344[];
#define CHECK_SPRITE_INDEX(i) \
    if (!((i) >= 0 && (i) < count)) { \
        FUN_002c0090(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); \
        for (;;) {} \
    }
#else
#define CHECK_SPRITE_INDEX(i)
#endif

/* Text or number drawn at a sprite's place, or the group of tile sheets of a portrait. */
struct CardPart {
    virtual void s0();
    virtual void Show(int off);         /* slot 1 */
    virtual void s2();
    virtual void s3();
    virtual void SetColor(unsigned);    /* slot 4 */
    virtual void SetLayer(int);         /* slot 5 */
    virtual void SetDepth(float);       /* slot 6 */
    char pad04[0x10 - 4];
    Sprite **sheet;                     /* 0x10 */
    int count;                          /* 0x14 */
    char pad18[0xf8 - 0x18];
    const char *text;                   /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int align;                          /* 0x138 */
    Sprite *Sheet(unsigned i) const { return sheet[i]; }
    inline void SetTile(int i, int tile);
};

struct Sprite {
    char pad00[0x20];
    CardPart *part;                     /* 0x20 */
    int tile;                           /* 0x24 */
    int firstTile;                      /* 0x28 */
    void SetTile(int t) { tile = t; firstTile = t; }
    void SetIcon(int n) { tile = firstTile + n; }
};

/* Gives sheet i its tile. */
inline void CardPart::SetTile(int i, int tile)
{
    CHECK_SPRITE_INDEX(i)
    sheet[i]->SetTile(tile);
}

/* One card (100 bytes). */
struct CardRec {
    int face;                           /* 0x00 */
    char name1[0x20];                   /* 0x04 */
    char name2[0x20];                   /* 0x24 */
    signed char doubles;                /* 0x44 */
    signed char used;                   /* 0x45 */
    signed char result;                 /* 0x46 0 = not played */
    unsigned char rank1;                /* 0x47 */
    unsigned char rank2;                /* 0x48 */
    char pad49[2];
    signed char marked;                 /* 0x4b */
    int score;                          /* 0x4c */
    char pad50[0x14];
};

struct CardPage {
    CardRec *data;
    unsigned size;
    unsigned cap;
};

struct CardScreen {
    char pad00[0x3c];
    char panes[0x98 - 0x3c];            /* 0x3c */
    CardPage pages[1];                  /* 0x98 */
    char pada4[0x400 - 0xa4];
    int blinkState;                     /* 0x400 */
    int blinkWait;                      /* 0x404 */
    char pad408[0x42c - 0x408];
    Sprite *blinkSprite;                /* 0x42c */
};

struct ResultIcons { int v[6]; };

#endif
