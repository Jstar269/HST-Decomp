/* The parts of a screen's layout and the tables that say which part goes where. */
#ifndef HST_SCREEN_PART_H
#define HST_SCREEN_PART_H

struct Sprite;

/* A part of the layout. */
struct LayoutPart {
    char pad00[4];
    short unk04;             /* 0x04 */
    char pad06[0x1a];
    Sprite *sprite;          /* 0x20 what draws the part */
    int handle;              /* 0x24 */
};

/* Which layer a part comes from, its id in the layer and where its handle is stored. */
struct PartDesc {
    int layer;
    int id;
    int handle;
};

/* The parts a screen keeps. The compiled code shows an index of another type than the loop counters. */
template <int count>
struct PartList {
    LayoutPart *item[count];
    LayoutPart *&operator[](long index) { return item[index]; }
};

#endif
