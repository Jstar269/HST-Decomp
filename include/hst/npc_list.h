/* NPC list of the lobby map (data/menu/npc_list): its rows per kind, the counts and the state of the menu page. */
#ifndef HST_NPC_LIST_H
#define HST_NPC_LIST_H

#include "hst/animator.h"

#define NPC_KINDS 10
#define NPC_CARDS 8

struct Str32 { char c[32]; Str32() {} };
struct Str16 { char c[16]; Str16() {} };

/* One row of the list: the spot and the names of the characters found there. */
struct Row {
    int number;           /* 0x00 */
    Str32 nameA;          /* 0x04 */
    Str32 nameB;          /* 0x24 */
    char isPair;          /* 0x44 */
    signed char hidden;   /* 0x45 */
    signed char visits;   /* 0x46 */
    unsigned char rankA;  /* 0x47 */
    unsigned char rankB;  /* 0x48 */
    signed char lobby;    /* 0x49 */
    signed char room;     /* 0x4a */
    signed char side;     /* 0x4b */
    int result;           /* 0x4c */
    int unk50;            /* 0x50 */
    Str16 id;             /* 0x54 */
};

struct RowVec {
    Row *data;
    unsigned size;
    unsigned cap;
    RowVec();
    ~RowVec();
    Row &operator[](unsigned i) { return data[i]; }
    unsigned Size() const { return size; }
    Row *begin() { return data; }
    Row *end() { return data + size; }
};

/* Spot record of the lobby map (0x6c bytes). */
struct Spot {
    char id[0x20];
    char pad20[8];
    unsigned char isPair; /* 0x28 */
    char pad29[6];
    signed char lobby;    /* 0x2f 1..10, 0 for an unused record */
    unsigned char room;   /* 0x30 */
    unsigned char unk31;  /* 0x31 */
    signed char hidden;   /* 0x32 */
    char pad33[3];
    short x;              /* 0x36 */
    short y;              /* 0x38 */
    short nameB;          /* 0x3a */
};

struct NpcListText;
struct NpcListLayout;

struct NpcListMatrix {
    float r0[4], r1[4], r2[4], r3[4];
};

/* Drawing node, the first base. */
struct DrawNode {
    DrawNode();
    virtual ~DrawNode();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    char pad04[0x38];
};

/* Object with a loaded layout, the second base. */
struct LayoutScreen {
    LayoutScreen();
    virtual ~LayoutScreen();
    char pad04[0x50];
};

/* The animator of a card's icon, with its constructor. */
struct NpcListIcon : public Animator {
    NpcListIcon();
};

/* The overlay for a cleared lobby; hst/npc_list_screen.h has its members (ClearOverlay). */
struct NpcListClear {
    char pad00[0x74];
    NpcListClear();
};

struct NpcList : public DrawNode, public LayoutScreen {
    unsigned char closing;   /* 0x090 */
    char pad091[3];
    int kind;                /* 0x094 list on show */
    RowVec rows[NPC_KINDS];  /* 0x098 */
    int total[NPC_KINDS];    /* 0x110 */
    int done[NPC_KINDS];     /* 0x138 */
    int doneCount;           /* 0x160 */
    int count;               /* 0x164 */
    unsigned char unk168;    /* 0x168 */
    unsigned char unk169;    /* 0x169 */
    char pad16a[2];
    int state;               /* 0x16c */
    char pad170[0x10];
    NpcListMatrix card[NPC_CARDS]; /* 0x180 matrix of each card's layer */
    int cardCount;           /* 0x380 */
    NpcListText *keyText;    /* 0x384 */
    unsigned char unk388;    /* 0x388 */
    unsigned char unk389;    /* 0x389 */
    unsigned char unk38a;    /* 0x38a */
    char pad38b;
    NpcListLayout *parent;   /* 0x38c */
    int unk390[6];           /* 0x390 */
    int cursor[NPC_KINDS];   /* 0x3a8 */
    int scroll[NPC_KINDS];   /* 0x3d0 */
    int level;               /* 0x3f8 */
    float volume;            /* 0x3fc */
    int unk400;              /* 0x400 */
    int unk404;              /* 0x404 */
    unsigned char unk408;    /* 0x408 */
    char pad409[3];
    Spot *spot;              /* 0x40c spot the list was opened for */
    int spotResult;          /* 0x410 */
    unsigned char hasSpot;   /* 0x414 */
    char pad415[3];
    int unk418;              /* 0x418 */
    NpcListIcon icon;        /* 0x41c */
    NpcListClear *lobbyClear;/* 0x4a8 */

    NpcList(void *owner);
    virtual ~NpcList();
};

#endif
