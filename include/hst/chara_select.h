/* The character select screen as a C++ class: its options for the game mode, its lists and its page. Names provisional. */
#ifndef HST_CHARA_SELECT_H
#define HST_CHARA_SELECT_H

#include "hst/param_csv.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the list has other addresses there. */
#ifdef HST_SHARING_MAIN
#define IntListPushBack FUN_00186404
#define IntListReserve FUN_00186448
#else
#define IntListPushBack FUN_00179d10
#define IntListReserve FUN_00179d54
#endif

extern "C" void *FUN_000114c0(void *, int, unsigned);

/* Base class of the scene nodes, with an out-of-line constructor. */
struct B_0001f06c {
    B_0001f06c();
    virtual ~B_0001f06c();
    char pad04[0x3c - 4];
};

struct SelectTag {};

/* List of pointers to the entries of the screen. */
struct SelectList {
    void **data;
    unsigned size;
    unsigned capacity;
    SelectList() : data(0), size(0), capacity(0) {}
};

struct IntList;
extern "C" {
void IntListPushBack(IntList *, const int *, SelectTag);
void IntListReserve(IntList *, unsigned);
}

/* List of numbers. */
struct IntList {
    int *data;
    unsigned size;
    unsigned capacity;
    IntList() : data(0), size(0), capacity(0) {}
    int &At(unsigned index) { return data[index]; }
    int &Back() { return At(size - 1); }
    void Reserve(unsigned count)
    {
        if (capacity < count)
            IntListReserve(this, count);
    }
    void Append(const int &value, SelectTag)
    {
        if (size < capacity) {
            size++;
            Back() = value;
        } else {
            IntListPushBack(this, &value, SelectTag());
        }
    }
    void PushBack(const int &value) { Append(value, SelectTag()); }
};

/* One row of faces with its entries. */
struct SelectRow {
    int top;
    int count;
    int cursor;
    SelectList entries;
    SelectList order;
    SelectRow()
    {
        top = 0;
        count = 0;
        cursor = 0;
    }
};

static inline void ClearInts(int *cell, int count)
{
    for (int i = 0; i < count; i++)
        *cell++ = 0;
}

struct SelectCosts {
    int cost[30];
    SelectCosts()
    {
        ClearInts(cost, 30);
    }
};

struct SelectFlags {
    int flag[51];
    SelectFlags()
    {
        ClearInts(flag, 51);
    }
};

struct SelectName {
    char text[12];
    SelectName() { FUN_000114c0(this, 0, sizeof(SelectName)); }
};

struct SelectRecord {
    int unk[5];
    SelectRecord()
    {
        for (int i = 0; i < 5; i++)
            unk[i] = 0;
    }
};

struct SelectMark {
    unsigned char value;
    SelectMark() { FUN_000114c0(this, 0, sizeof(SelectMark)); }
};

struct SlotOwner;
struct ChrSelPage;          /* hst/chrsel_page.h */
struct SelectLight;

/* What the settings keep for one character (the 56-byte entries of hst/settings_block.h). */
struct SelectEntry {
    char pad00;
    unsigned char level;    /* 0x01 */
    short count;            /* 0x02 */
    float rate;             /* 0x04 */
};

enum { SELECT_CHARAS = 15, SELECT_KINDS = 5, SELECT_ROW_CELLS = 640 };

struct CharaSelect : B_0001f06c {
    CharaSelect();
    virtual ~CharaSelect();
    bool IsClose(int side) const;

    bool unk3c;             /* 0x3c, what the game mode allows */
    bool unk3d;
    bool unk3e;
    bool unk3f;
    bool unk40;
    bool unk41;
    bool unk42;
    bool unk43;
    bool unk44;
    bool unk45;
    bool handicap;          /* 0x46 */
    int handicapLevel;      /* 0x48 */
    bool unk4c;
    bool unk4d;
    bool shares;            /* 0x4e, the other console owns one of the players */
    bool sharesPartner;
    bool sharesSelf;
    int shareIndex;         /* 0x54 */
    int shareIndexPartner;  /* 0x58 */
    unsigned char unk5c;
    unsigned char unk5d;
    bool unk5e;
    int rival[2];           /* 0x60 */
    bool unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int guest[2];           /* 0x80 */
    int guests;             /* 0x88 */
    int level;              /* 0x8c */
    int unk90;
    bool unk94;
    bool unk95;
    unsigned char unk96;
    char name[0xb8 - 0x97]; /* 0x97 */
    int choice[2];          /* 0xb8 */
    int entryLevel[SELECT_CHARAS];   /* 0xc0 */
    int entryCount[SELECT_CHARAS];   /* 0xfc */
    float entryRate[SELECT_CHARAS];  /* 0x138 */
    ChrSelPage *page;       /* 0x174 */
    SlotOwner *slots;
    SelectLight *light;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int players;            /* 0x198 */
    int unk19c;
    char pad1a0[4];
    SelectList list1a4;
    SelectList list1b0;
    SelectList list1bc;
    SelectList list1c8;
    int unk1d4;
    SelectList list1d8;
    SelectList list1e4;
    SelectList list1f0;
    SelectList list1fc;
    SelectList list208;
    ParamCsv table214;
    ParamCsv table244;
    ParamCsv table274;
    SelectCosts costs;      /* 0x2a4 */
    SelectFlags flags;      /* 0x31c */
    SelectEntry *(*entry)(int);           /* 0x3e8 */
    void (*unk3ec)(int);
    char pad3f0[0x4f0 - 0x3f0];
    SelectRow row4f0;
    SelectRow row514;
    char pad538[0x53c - 0x538];
    void (*setChoice)(int);                 /* 0x53c */
    int (*getChoice)();
    void (*setCount)(int, int);
    int (*unk548)();
    void (*setLevel)(int, int);
    int (*unk550)();
    char pad554[8];
    int *rivals;            /* 0x55c */
    int unk560;
    int unk564;
    int unk568;
    int unk56c;
    int unk570;
    char pad574[0x580 - 0x574];
    int unk580;
    int unk584;
    int unk588;
    char pad58c[0x59c - 0x58c];
    bool unk59c;
    char pad59d;
    SelectName name59e;
    SelectName name5aa;
    char pad5b6[0x5b8 - 0x5b6];
    int unk5b8;
    int kindCount;          /* 0x5bc */
    IntList kinds;          /* 0x5c0 */
    SelectRecord record[SELECT_KINDS];
    int unk630;
    int unk634;
    bool unk638;
    bool unk639;
    bool unk63a;
    SelectMark mark63b[SELECT_ROW_CELLS];
    SelectMark mark8bb[SELECT_ROW_CELLS];
    SelectMark markb3b[SELECT_ROW_CELLS];
};

#endif
