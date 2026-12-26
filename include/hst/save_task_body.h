/* The body of the save task (SaveTaskBody in its messages): the memory stick file, the requests that wait and the
   keyboard for the user's name. C++ only. */
#ifndef HST_SAVE_TASK_BODY_H
#define HST_SAVE_TASK_BODY_H

#include "hst/data_pack.h"
#include "hst/vshistory.h"

/* The saved data as it lies in memory. */
struct SaveFile {
    char pad00[0x18];
    unsigned long long stamp;       /* 0x18 the file starts here */
    char userName[0x18];            /* 0x20 */
    unsigned short year;            /* 0x38 */
    unsigned short month;           /* 0x3a */
    unsigned short day;             /* 0x3c */
    char pad3e[0x48 - 0x3e];
    unsigned playFrames;            /* 0x48 */
    char pad4c[0x80 - 0x4c];
    int record[(0x979c0 - 0x80) / 4]; /* 0x80 the player's record */
};

struct FlagEntry;
struct FlagPair;

/* An older save file as it was read: its tables are found through offsets. */
struct LoadedFile {
    char pad00[0x20];
    char userName[0x50 - 0x20];     /* 0x20 */
    int entriesOffset;              /* 0x50 */
    int pairsOffset;                /* 0x54 */
    int firstOffset;                /* 0x58 */
    int secondOffset;               /* 0x5c */
    int thirdOffset;                /* 0x60 */
    int idOffset;                   /* 0x64 */

    const int *Id() const { return (const int *)((const char *)this + idOffset); }
    const FlagEntry *Entries() const { return (const FlagEntry *)((const char *)this + entriesOffset); }
    const FlagPair *Pairs() const { return (const FlagPair *)((const char *)this + pairsOffset); }
    const unsigned char *First() const { return (const unsigned char *)this + firstOffset; }
    const unsigned char *Second() const { return (const unsigned char *)this + secondOffset; }
    const unsigned char *Third() const { return (const unsigned char *)this + thirdOffset; }
};

/* The requests that wait for the running one: a deque of blocks of 128 numbers in a ring of block pointers. */
struct RequestQueue {
    enum { BLOCK_ELEMS = 128 };
    unsigned capacity;              /* 0x00 of the ring */
    unsigned blockCount;            /* 0x04 */
    unsigned firstBlock;            /* 0x08 */
    int **blocks;                   /* 0x0c */
    unsigned first;                 /* 0x10 */
    unsigned count;                 /* 0x14 */

    bool empty() const { return count == 0; }
    int *Block(unsigned i) { return blocks[(firstBlock + i) % capacity]; }
    int &front() { return Block(first / BLOCK_ELEMS)[first % BLOCK_ELEMS]; }
};

/* What the system keyboard is asked for. */
struct KeyboardParam {
    char pad00[0x1c];
    const unsigned short *title;    /* 0x1c */
    const unsigned short *initial;  /* 0x20 */
    int length;                     /* 0x24 */
    unsigned short *out;            /* 0x28 */
    int result;                     /* 0x2c */
    int limit;                      /* 0x30 */
};

/* The object that talks to the system's save dialog; hst/data_pack.h has the rest of it. */
struct SavePack {
    char pad000[0x788];
    unsigned long long stamp;       /* 0x788 of the file on the memory stick */
};

struct SaveKeyboard {
    char pad00[0x70];
    KeyboardParam *param;           /* 0x70 */
};

struct SaveTaskBody {
    int frames;                     /* 0x000 */
    int stateFrames;                /* 0x004 */
    int state;                      /* 0x008 */
    int lastState;                  /* 0x00c */
    SavePack *pack;                 /* 0x010 */
    PackConfig config;              /* 0x014 */
    PackConfig oldConfig;           /* 0x060 for the file of the other game */
    bool succeeded;                 /* 0x0ac */
    bool saved;                     /* 0x0ad */
    bool checked;                   /* 0x0ae */
    int request;                    /* 0x0b0 */
    RequestQueue pending;           /* 0x0b4 */
    char message[0x180];            /* 0x0cc */
    char detail[0x34];              /* 0x24c */
    SaveKeyboard *keyboard;         /* 0x280 */
    unsigned short typed[64];       /* 0x284 */
    StrPair userName;               /* 0x304 */
    void *unk31c;                   /* 0x31c */
    StrPair keyboardTitle;          /* 0x320 */
    char titleText[0xc0];           /* 0x338 */
    char oldTitleText[0xc0];        /* 0x3f8 */
    char wrapped[0xc0];             /* 0x4b8 */
    LoadedFile *loaded;             /* 0x578 */
};

#endif
