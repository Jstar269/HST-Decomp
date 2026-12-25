/* Character-select screen of the ad-hoc game: the screen object, the peer record it follows and its slot data. */
#ifndef HST_CHAR_SELECT_SCREEN_H
#define HST_CHAR_SELECT_SCREEN_H

#include "hst/item_owner.h"
#include "hst/pad_state.h"
#include "hst/rival_chara.h"

/* Character slot shown by the screen (0x30 bytes). */
struct CharaSlot {
    unsigned char used;         /* 0x00 */
    char pad01[3];
    CharaRec *rec;              /* 0x04 */
    unsigned char unk08;
    unsigned char side;         /* 0x09 */
    unsigned char unk0a;
    int level;                  /* 0x0c */
    char pad10[0x20];
};

/* Scrolled list position. */
struct ListCursor { int index; };

/* The other console's state. */
struct SelectPeer {
    char pad00[0x40];
    CharaRec rec;               /* 0x40 */
    char paddc[0xe0 - 0xdc];
    signed char level;          /* 0xe0 */
    char pade1[0x10c - 0xe1];
    char name[0x3ac - 0x10c];   /* 0x10c */
    int scene;                  /* 0x3ac */
    char pad3b0[8];
    int state;                  /* 0x3b8 */
};

struct SelectSub { char pad00[0x20]; };

struct IntCells {
    int *data;
    unsigned count;
    int capacity;
    int &operator[](unsigned i) { return data[i]; }
};

struct UShortPtrList {
    unsigned short **data;
    unsigned count;
    int capacity;
    unsigned short *&operator[](unsigned i) { return data[i]; }
};

struct IntPtrList {
    int **data;
    unsigned count;
    int capacity;
    int *&operator[](unsigned i) { return data[i]; }
};

struct CharSelectScreen {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
    int state;                  /* 0x40 */
    char pad44[0x60 - 0x44];
    int frames;                 /* 0x60 */
    int costume;                /* 0x64 */
    SelectSub sub;              /* 0x68 */
    ItemOwner *models;          /* 0x88 */
    char pad8c[4];
    char fade[0xd4 - 0x90];     /* 0x90 */
    unsigned heldLeft;          /* 0xd4 */
    unsigned heldRight;
    unsigned heldUp;
    unsigned heldDown;
    char pade4[0x116 - 0xe4];
    unsigned short prize;       /* 0x116 */
    char pad118[0x160 - 0x118];
    CharaSlot *slots;           /* 0x160 */
    char pad164[0x16c - 0x164];
    CharaRec recs[2];           /* 0x16c */
    unsigned char online;       /* 0x2a4 */
    char pad2a5[3];
    int ready;                  /* 0x2a8 */
    char pad2ac[0x2b8 - 0x2ac];
    unsigned char peerWaits;    /* 0x2b8 */
    char pad2b9[0x2c4 - 0x2b9];
    int prizeRow;               /* 0x2c4 */
    char pad2c8[0x2d8 - 0x2c8];
    unsigned char prizeListed;  /* 0x2d8 */
    char pad2d9[0x2e4 - 0x2d9];
    int unk2e4;
    char pad2e8[4];
    int unk2ec;
    char pad2f0[4];
    ListCursor unk2f4;
    char pad2f8[0x300 - 0x2f8];
    int courtRow;               /* 0x300 */
    char pad304[0x318 - 0x304];
    int unk318;
    int unk31c;
    char pad320[0x378 - 0x320];
    UShortPtrList prizes;       /* 0x378 */
    IntPtrList courts;          /* 0x384 */
    char pad390[0x3a1 - 0x390];
    unsigned char altView;      /* 0x3a1 */
    char pad3a2[0x484 - 0x3a2];
    unsigned char modelPending; /* 0x484 */
};

#endif
