/* The menu of an exhibition match (data/menu/exhibition/exhiviton.lay): layers and pictures of its layout and the state of the choice. */
#ifndef HST_EXHIBITION_MENU_H
#define HST_EXHIBITION_MENU_H

enum { LAYER_COUNT = 18, ITEM_COUNT = 78, PLACE_COUNT = 10, MARK_ROWS = 4 };
/* Rows of the item table. */
enum {
    ITEM_CURSOR = 1, ITEM_MARK_LEFT = 2, ITEM_MARK_RIGHT = 3, ITEM_NUMBER = 9, ITEM_PLACE = 13, ITEM_FACE = 15,
    ITEM_TITLE = 16, ITEM_PICKED_NAME = 28, ITEM_NAME = 32, ITEM_ASK = 37, ITEM_ASK_RIVAL = 38, ITEM_BACK = 73, ITEM_COVER = 77
};
/* Layers that show or hide with the kind of the match. */
enum {
    LAYER_SINGLE = 10, LAYER_PAIR = 11, LAYER_ANY = 12, LAYER_FACE_SINGLE = 14, LAYER_FACE_PAIR = 15, LAYER_FACE_ANY = 16
};
/* ExhibitionMenu::state */
enum {
    EXHIBITION_LEFT, EXHIBITION_KIND, EXHIBITION_LEVEL, EXHIBITION_PICK, EXHIBITION_PICK_RIVAL, EXHIBITION_START,
    EXHIBITION_START_RIVAL
};

struct Picture;

struct Group {
    char pad00[0x10];
    Picture **picture;     /* 0x10 */
};

struct Model {
    virtual void m0();
    virtual void Hide(bool hidden);
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void SetOrder(int order);
    virtual void SetDepth(float depth);
    char pad04[0xd8 - 4];
    int unkd8;             /* 0xd8 */
    int cell;              /* 0xdc */
    char pade0[0x114 - 0xe0];
    unsigned char unk114;  /* 0x114 */
    void Rewind() { unkd8 = 0; unk114 = 1; }
};

struct Picture {
    char pad00[4];
    short x0;              /* 0x04 */
    short y0;
    short x1;              /* 0x08 */
    short y1;
    char pad0c[0x20 - 0xc];
    union {
        Group *group;      /* 0x20 */
        Model *model;
    };
    int cell[2];           /* 0x24 */
};

struct Layer {
    virtual void m0();
    virtual void Hide(bool hidden);
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void SetOrder(int order);
    char pad04[0x30 - 4];
    float mat[4][4];       /* 0x30 */
    char pad70[8];
    float alpha;           /* 0x78 */
};

struct ItemDef {
    int layer;
    const char *name;      /* the "group" name stands for the next picture of the group before it */
    int cell;
};

struct Place {
    float x, y, alpha;
};

struct ScrollItem;

struct Face {
    virtual void m0();
    virtual void m1();
    virtual void Update();
    virtual void Draw();
};

struct FaceTexture;

struct ItemVec {
    ScrollItem **data;
    int size;
    int capacity;
    ItemVec() : data(0), size(0), capacity(0) {}
    ~ItemVec();
};

#include "hst/menu_page.h"

struct ExhibitionMenu : MENU_PAGE {
    Layer *layer[LAYER_COUNT]; /* 0x054 */
    Picture *item[ITEM_COUNT]; /* 0x09c */
    Model *cursor;         /* 0x1d4 */
    Face *face;            /* 0x1d8 */
    FaceTexture *faceTexture[16]; /* 0x1dc */
    FaceTexture *coverTexture; /* 0x21c */
    Place place[LAYER_COUNT]; /* 0x220 */
    int state;             /* 0x2f8 */
    int picked;            /* 0x2fc */
    int rival;             /* 0x300 */
    int level;             /* 0x304 */
    int count;             /* 0x308 */
    int unk30c;            /* 0x30c there is a fourth level */
    unsigned char unk310;  /* 0x310 the fourth level is new: its button swells */
    char pad311[3];
    int unk314;            /* 0x314 degrees of that */
    unsigned char single;  /* 0x318 one picture stands for both players */
    unsigned char moreAbove; /* 0x319 */
    unsigned char moreBelow; /* 0x31a */
    char pad31b;
    int unk31c;            /* 0x31c frames of the choice of a character */
    int unk320;            /* 0x320 frames of the choice of the level */
    char pad324[0x32c - 0x324];
    int unk32c;            /* 0x32c */
    int unk330;            /* 0x330 */
    int unk334;            /* 0x334 */
    char pad338[4];
    int unk33c;            /* 0x33c */
    char pad340[4];
    int unk344;            /* 0x344 */
    char pad348[4];
    float faceX;           /* 0x34c how far the first face is from its place while it is alone */
    ItemVec items;         /* 0x350 */
    int row;               /* 0x35c */
    int pickedRow;         /* 0x360 */
    int top;               /* 0x364 */
    int repeat[4];         /* 0x368 of the pad: up, down, left, right */
    int unk378;            /* 0x378 */
    int unk37c;            /* 0x37c */
    int unk380;            /* 0x380 */
    ExhibitionMenu();
    virtual void v0();
    const int &State() const { return state; }
    bool PicksRival() { return state == EXHIBITION_PICK_RIVAL || state == EXHIBITION_START_RIVAL; }
    /* The cursor of the rival stands on the row of the character. */
    bool OnPickedRow()
    {
        bool same = false;
        if (PicksRival())
            same = row == pickedRow;
        return same;
    }
    int Current() { return PicksRival() ? rival : picked; }
};

static inline void SetCell(Picture *picture, int cell)
{
    picture->cell[0] = cell;
    picture->cell[1] = cell;
}

#endif
