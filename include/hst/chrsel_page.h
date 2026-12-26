/* The character select page with its dress-up part: the C++ class behind the C view hst/chrsel_screen.h, with the members
   that its constructor clears. Names provisional. */
#ifndef HST_CHRSEL_PAGE_H
#define HST_CHRSEL_PAGE_H

#include "hst/animator.h"

/* Constructor of an animator. */
#ifdef HST_SHARING_MAIN
#define PAGE_ANIM_INIT FUN_0022664c
#else
#define PAGE_ANIM_INIT FUN_002175a4
#endif

struct PageAnim;
extern "C" void *PAGE_ANIM_INIT(PageAnim *);

struct PageAnim {
    Animator state;
    PageAnim() { PAGE_ANIM_INIT(this); }
};

/* Picture of the layout file: its rectangle and its part number. */
struct PageSprite {
    unsigned color;
    short x0;               /* 0x04 */
    short y0;
    short x1;
    short y1;
    char pad0c[0x24 - 0xc];
    int part;               /* 0x24 */
};

/* Slots of the page; the layout file fills them in. */
struct PartSlot {
    void *part;
    PartSlot() : part(0) {}
};

struct SpriteSlot {
    PageSprite *sprite;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    SpriteSlot() : sprite(0), unk04(0), unk08(0), unk0c(0), unk10(0) {}
};

struct TextSlot {
    void *text;
    int unk04;
    int unk08;
    TextSlot() : text(0), unk04(0), unk08(0) {}
};

struct PairSlot {
    void *part;
    int unk04;
    PairSlot() : part(0), unk04(0) {}
};

/* Table of pictures, read from a file (FUN_000ff7d8). */
struct PictureTable {
    char pad00[0xc];
    PictureTable();
    ~PictureTable();
};

/* Chip on the dress-up page: its picture, the part shown and its place. */
struct PageChip {
    PageSprite *sprite;
    int part;
    int x;
    int y;
    int unk10;
    PageChip();
};

struct ChipLayer;
struct PageLayout;
struct PageScene;
struct PagePicture;

enum {
    PAGE_PICTURES = 4,
    PAGE_PICTURE_TABLES = 10,
    /* slots of the dress-up part */
    DRESS_SHADE = 10,
    DRESS_CHIP = 34,
    DRESS_CHIP_RIGHT = DRESS_CHIP + 1,
    DRESS_CHIP_BELOW = DRESS_CHIP + 4,
    DRESS_CLIP = 46,
    DRESS_FRAME = 62
};

struct ChrSelPage {
    virtual void Destroy(int);
    void *unk0004;                  /* 0x0004 */
    void *owner;                    /* 0x0008 */
    bool unk000c;
    bool unk000d;
    char pad000e[2];
    PageScene *scene;               /* 0x0010 */
    PartSlot parts0014[12];         /* 0x0014 */
    SpriteSlot sprites0044[214];    /* 0x0044 */
    TextSlot texts10fc[11];         /* 0x10fc */
    char pad1180[4];
    int unk1184;                    /* 0x1184 */
    PairSlot pairs1188[5];          /* 0x1188 */
    PairSlot pairs11b0[5];          /* 0x11b0 */
    PairSlot pairs11d8[5];          /* 0x11d8 */
    PairSlot pairs1200[5];          /* 0x1200 */
    PagePicture *picture[PAGE_PICTURES]; /* 0x1228 */
    char pad1238[0x1250 - 0x1238];
    bool unk1250;                   /* 0x1250 */
    char pad1251[3];
    PageAnim anim1254;              /* 0x1254 */
    PageAnim anim12e0;              /* 0x12e0 */
    PageAnim anim136c;              /* 0x136c */
    PageAnim anim13f8;              /* 0x13f8 */
    PageAnim anim1484;              /* 0x1484 */
    PageAnim anim1510;              /* 0x1510 */
    PageAnim anim159c;              /* 0x159c */
    PageAnim anim1628;              /* 0x1628 */
    PageAnim anim16b4;              /* 0x16b4 */
    int unk1740;                    /* 0x1740 */
    char pad1744[0x1f44 - 0x1744];
    bool unk1f44;                   /* 0x1f44 */
    bool unk1f45;                   /* 0x1f45 */
    char pad1f46[2];
    PageLayout *dressLayout;        /* 0x1f48 */
    PartSlot dressParts[10];        /* 0x1f4c */
    SpriteSlot dressSprites[107];   /* 0x1f74 */
    TextSlot dressTexts[5];         /* 0x27d0 */
    SpriteSlot sprites280c[4];      /* 0x280c */
    char pad285c[0x2864 - 0x285c];
    int unk2864;                    /* 0x2864 */
    PartSlot parts2868[1];          /* 0x2868 */
    TextSlot texts286c[1];          /* 0x286c */
    ChipLayer *plateLayer;          /* 0x2878 */
    PageChip *plates;
    ChipLayer *shadeLayer;          /* 0x2880 */
    PageChip *shades;
    ChipLayer *headLayer;           /* 0x2888 */
    PageChip *heads;
    PageChip *headsBefore;
    ChipLayer *bodyLayer;           /* 0x2894 */
    PageChip *bodies;
    PageChip *bodiesBefore;
    ChipLayer *accessoryLayer;      /* 0x28a0 */
    PageChip *accessories;
    ChipLayer *frameLayer;          /* 0x28a8 */
    PageChip *frames;
    PictureTable bodyPictures[PAGE_PICTURE_TABLES];      /* 0x28b0 */
    PictureTable headPictures[PAGE_PICTURE_TABLES];      /* 0x2928 */
    PictureTable accessoryPictures[PAGE_PICTURE_TABLES]; /* 0x29a0 */
    int unk2a18;                    /* 0x2a18 */
    int unk2a1c;
    int unk2a20;
    int chipCount;                  /* 0x2a24 */
    int unk2a28;                    /* 0x2a28 */
    char pad2a2c[4];

    ChrSelPage();
};

#endif
