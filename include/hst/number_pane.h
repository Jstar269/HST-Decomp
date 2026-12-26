/* Number pane: a row of digit sprites that shows one number, right to left, with its point, sign and dash. */
#ifndef HST_NUMBER_PANE_H
#define HST_NUMBER_PANE_H

#ifdef __cplusplus
struct NumberDigit {
    int pad00;
    short x0, y0, x1, y1;       /* 0x04 rectangle */
    short pad0c;
    unsigned short flags;       /* 0x0e bits 0 and 1: not drawn */
    char pad10[0x14];
    int frame, last_frame;      /* 0x24 picture of the sheet */

    short Width() const { return x1 - x0; }
    short Height() const { return y1 - y0; }
    void ShiftX(short d)
    {
        x0 += d;
        x1 += d;
    }
    void MoveX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
    void MoveY(short y)
    {
        short d = y - y0;
        y0 = y;
        y1 += d;
    }
    void MoveTo(short x, short y)
    {
        MoveX(x);
        MoveY(y);
    }
};

#ifdef HST_SPRITE_ASSERT
#include "hst/sprite_assert.h"     /* the Sharing module checks each index */
#endif

struct NumberPane {
    char pad00[0x10];
    NumberDigit **items;        /* 0x10 */
    int count;                  /* 0x14 */
    char pad18[0xfc - 0x18];
    int zero_frame;             /* 0xfc picture of the digit 0; 11 plus, 12 minus */
    int width;                  /* 0x100 of a digit */
    int height;                 /* 0x104 */
    int gap;                    /* 0x108 between two digits */
    int pane_width;             /* 0x10c */
    int unk110;                 /* 0x110 */
    bool hide_zeros;            /* 0x114 leading zeros are not drawn */
    char pad115[3];
    int align;                  /* 0x118 0 right, 1 centre, 2 left */
    int point_frame;            /* 0x11c */
    int unk120;                 /* 0x120 */
    int dash_frame;             /* 0x124 */
    int unk128;                 /* 0x128 */
    int x;                      /* 0x12c */

    NumberDigit *&Item(unsigned i) { return items[i]; }
#ifdef HST_SPRITE_ASSERT
    void Check(int sprite_index) const { CHECK_SPRITE; }
    NumberDigit *GetSprite(int sprite_index)
    {
        CHECK_SPRITE;
        return Item(sprite_index);
    }
#endif
};
#endif

#endif
