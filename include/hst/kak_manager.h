/* The character confirmation screen of a match (kak_manager.cpp in the Sharing module), as its constructor and
   destructor see it; hst/char_select_screen.h has the view of its frame function. C++ only; names provisional. */
#ifndef HST_KAK_MANAGER_H
#define HST_KAK_MANAGER_H

#include "hst/chara_select.h"
#include "hst/param_csv.h"
#include "hst/rival_chara.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same functions have other addresses there. */
#ifdef HST_SHARING_MAIN
#define KakClear FUN_000114c0
#define KakPagesInit FUN_001bb56c
#define KakFadeInit FUN_001b6618
#define KakDestroySlots FUN_001b3500
#define KakDestroyRows FUN_001b3738
#define KakDestroyKinds FUN_001b3824
#define KakDestroyItems FUN_001b390c
#define KakDestroyPrizes FUN_001b3ab4
#define KakDestroyCourts FUN_001b3c5c
#define KakDestroyNames FUN_001b3f94
#define KakDestroyFlags FUN_000550a0
#else
#define KakClear FUN_000114c0
#define KakPagesInit FUN_001ade94
#define KakFadeInit FUN_001a904c
#define KakDestroySlots FUN_001a5f34
#define KakDestroyRows FUN_001a616c
#define KakDestroyKinds FUN_001a6258
#define KakDestroyItems FUN_001a6340
#define KakDestroyPrizes FUN_001a64e8
#define KakDestroyCourts FUN_001a6690
#define KakDestroyNames FUN_001a69c8
#define KakDestroyFlags FUN_00054554
#endif

struct KakPages;
struct KakFade;

extern "C" {
void *KakClear(void *, int, unsigned);
KakPages *KakPagesInit(KakPages *);
KakFade *KakFadeInit(KakFade *);
void KakDestroySlots(void *, int);
void KakDestroyRows(void *, int);
void KakDestroyKinds(void *, int);
void KakDestroyItems(void *, int);
void KakDestroyPrizes(void *, int);
void KakDestroyCourts(void *, int);
void KakDestroyNames(void *, int);
void KakDestroyFlags(void *, int);
}

struct ByteTriple { unsigned char a, b, c; };

inline CharaRec::CharaRec()
{
    KakClear(this, 0, sizeof(CharaRec));
    h22 = 0xffff;
    h20 = 0xffff;
    a00[0] = -1;
    a00[1] = -1;
    a00[2] = -1;
    a00[3] = -1;
    a00[4] = -1;
    a00[5] = -1;
    h7a = -1;
    s54[0] = '-';
    s54[1] = '1';
    s54[2] = 0;
    s68[0] = '-';
    s68[1] = '1';
    s68[2] = 0;
}

/* One row of the match table (108 bytes). */
struct KakMatch {
    char name[16];              /* 0x00 */
    unsigned short unk10;
    char unk12[16];
    short unk22;                /* 0x22 */
    short unk24;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char kind;         /* 0x28 */
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    signed char unk2c;
    signed char unk2d;
    unsigned char unk2e;
    signed char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    signed char unk32;
    unsigned char hasNpc1;      /* 0x33 */
    unsigned char hasNpc2;
    short unk36;                /* 0x36 */
    short unk38;
    short unk3a;
    short unk3c;
    char npc1[16];              /* 0x3e */
    char npc2[16];              /* 0x4e */
    ByteTriple unk5e;
    CharaTriple unk62;
    short unk68;
    short unk6a;
    KakMatch()
    {
        KakClear(this, 0, sizeof(KakMatch));
        unk68 = -1;
        unk6a = -1;
        unk24 = -1;
    }
};

/* Clears `count` words. */
static inline void KakClearWords(int *cell, int count)
{
    for (int i = 0; i < count; i++)
        *cell++ = 0;
}

/* Slot of one player on the screen (48 bytes, cleared as words). */
struct KakSlot {
    unsigned char used;         /* 0x00 */
    CharaRec *rec;              /* 0x04 */
    unsigned char playable;     /* 0x08 */
    unsigned char side;         /* 0x09 */
    unsigned char unk0a;
    int level;                  /* 0x0c */
    char name[32];              /* 0x10 */
    KakSlot()
    {
        KakClearWords((int *)this, sizeof(KakSlot) / sizeof(int));
    }
};

/* Vector of the library, with the destructor of its element type. */
template <class T, void (*Destroy)(void *, int)> struct KakVecBase {
    T *data;
    unsigned count;
    unsigned capacity;
    KakVecBase() : data(0), count(0), capacity(0) {}
    ~KakVecBase() { Destroy(this, 0); }
};

template <class T, void (*Destroy)(void *, int)> struct KakVec : KakVecBase<T, Destroy> {
    T &operator[](unsigned i) { return this->data[i]; }
};

/* Plain int vector, one row of a table. */
struct KakRow {
    int *data;
    unsigned count;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};

typedef KakVec<KakSlot, KakDestroySlots> KakSlotList;
typedef KakVec<KakRow, KakDestroyRows> KakRows;
typedef KakVec<int, KakDestroyKinds> KakKinds;
typedef KakVec<int, KakDestroyItems> KakItems;
typedef KakVec<void *, KakDestroyPrizes> KakPrizes;
typedef KakVec<void *, KakDestroyCourts> KakCourts;
typedef KakVec<KakRow, KakDestroyNames> KakNames;
typedef KakVec<int, KakDestroyFlags> KakFlags;

struct KakPages {
    void *vtable;
    char pad04[0x20 - 4];
    KakPages() { KakPagesInit(this); }
    ~KakPages();
};

struct KakFade {
    void *vtable;
    char pad04[0x20 - 4];
    KakFade() { KakFadeInit(this); }
    ~KakFade();
};

enum { KAK_HANDLES = 9 };

struct KakHandles {
    void *ptr[KAK_HANDLES];
    KakHandles()
    {
        void **p = ptr;
        for (int i = 0; i < KAK_HANDLES; i++)
            *p++ = 0;
    }
};

struct KakPair {
    int a, b;
    KakPair() : a(0), b(0) {}
};

struct KakModels;

typedef int (*CharaGetter)();
typedef void (*CharaSetter)(int);

enum { KAK_SLOTS = 4 };

struct KakManager : B_0001f06c {
    int mode;                   /* 0x03c */
    int state;                  /* 0x040 */
    int next;
    int result;                 /* 0x048 */
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char returning;    /* 0x050 */
    int unk54;
    unsigned char unk58;
    unsigned char handicap1;    /* 0x059 */
    unsigned char handicap2;    /* 0x05a */
    unsigned char unk5b;
    unsigned char unk5c[KAK_SLOTS];
    int frames;                 /* 0x060 */
    int costume;                /* 0x064 */
    KakPages pages;             /* 0x068 */
    KakModels *models;          /* 0x088 */
    char pad8c[4];
    KakFade fade;               /* 0x090 */
    char padb0[0xd0 - 0xb0];
    int level;                  /* 0x0d0 */
    int heldLeft;
    int heldRight;
    int heldUp;
    int heldDown;
    int unke4;
    int unke8;
    CharaSetter setChara;       /* 0x0ec */
    CharaGetter getChara;       /* 0x0f0 */
    KakMatch match;             /* 0x0f4 */
    KakSlotList slots;          /* 0x160 */
    CharaRec rec1;              /* 0x16c */
    CharaRec rec2;              /* 0x208 */
    unsigned char online;       /* 0x2a4 */
    unsigned char host;         /* 0x2a5 */
    int ready;                  /* 0x2a8 */
    int delayCount;
    int endCount;               /* 0x2b0 */
    int timeoutCount;
    unsigned char peerWaits;    /* 0x2b8 */
    int unk2bc;
    int unk2c0;
    int prizeRow;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    unsigned char prizeListed;  /* 0x2d8 */
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int courtRow;               /* 0x300 */
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318[2];              /* 0x318 */
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    KakRows rows330;            /* 0x330 */
    KakRows rows33c;
    KakKinds kinds;
    KakFlags kindOn;
    KakItems items;
    KakFlags itemOn;
    KakPrizes prizes;           /* 0x378 */
    KakCourts courts;           /* 0x384 */
    KakNames rows390;           /* 0x390 */
    int holdCount;              /* 0x39c */
    unsigned char unk3a0;
    unsigned char altView;
    int unk3a4[KAK_SLOTS];
    void *unk3b4[KAK_SLOTS];
    ParamCsv csv3c4;            /* 0x3c4 */
    ParamCsv csv3f4;
    KakPair unk424;
    KakHandles unk42c;          /* 0x42c */
    ParamCsv csv450;            /* 0x450 */
    int unk480;
    unsigned char modelPending; /* 0x484 */
    void *heap;                 /* 0x488 */
    unsigned char fromTable;    /* 0x48c */
    KakManager(const KakMatch *row, unsigned char fromTable, int, int, CharaRec *pNpc1, CharaRec *pNpc2);
    virtual void Update();      /* its frame function; defined with the others */
    virtual ~KakManager();
};

#endif
