/* HSTMATCH module=EBOOT.BIN start=0x0022cdd0 end=0x0022d250 symbol=__ct__14OptionLayouterFb lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with its members and plain arrays; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

enum { PANE_COUNT = 3, ITEM_COUNT = 70, SUB_COUNT = 12, TABLE_COUNT = 15 };

class VObj {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5(int);
    virtual void m6(float);
};
struct OptionItem {
    void *vt;
    short x, y;
    char pad8[0x18];
    VObj *child;
    int unk24;
};
struct ItemExtra : VObj {
    char pad4[0xd8 - 4];
    int unkD8;
    char padDC[0x114 - 0xdc];
    unsigned char unk114;
    char pad115[0x12c - 0x115];
    unsigned char unk12c;
};
struct Entry {
    int idx;   /* index into the pane list */
    int id;
    int out;
};

/* A list of numbers, empty at first. */
struct IntList {
    int *data;
    unsigned size;
    unsigned cap;
    IntList();
    ~IntList();
};

/* A pair of lists; the options keep three of them. */
struct ListPair {
    int first[3];
    int second[3];
    ListPair()
    {
        first[0] = 0; first[1] = 0; first[2] = 0;
        second[0] = 0; second[1] = 0; second[2] = 0;
    }
};

/* The layout of the option screen (option_layouter.lay). */
struct OptionLayouter : B_00102e38 {
    OptionLayouter(bool shifted);
    virtual ~OptionLayouter();
    virtual void Start();

    unsigned char unk54;
    ListPair unk58;
    ListPair unk70;
    ListPair unk88;
    unsigned char unkA0;
    int unkA4[5];
    unsigned char unkB8;
    VObj *panes[PANE_COUNT];
    OptionItem *items[ITEM_COUNT];
    VObj *subs[SUB_COUNT];
    ItemExtra *extra;
    void *unk214;
    int pad218;
    void *unk21c;
    void *unk220;
    int unk224[8];
    char pad244[0x290 - 0x244];
    IntList unk290[TABLE_COUNT];        /* 0x290 */
    IntList unk344[TABLE_COUNT];        /* 0x344 */
    char pad3f8[0x404 - 0x3f8];
    int unk404;
    int unk408;
    int unk40c;
    int unk410;
    int unk414;
};
extern "C" {
extern unsigned char DAT_002f332c;
extern int DAT_0034a318[TABLE_COUNT];
extern int DAT_002c9b38[TABLE_COUNT];
extern char DAT_002f3480[];
extern float DAT_002f2bd4;
extern int DAT_002f2bf0[PANE_COUNT];
extern Entry DAT_002f2fb4[ITEM_COUNT];
extern int DAT_002f32fc[SUB_COUNT];
extern int DAT_003386c8;
extern int DAT_0034a114;
extern int DAT_003415d4;
extern int DAT_0034b350;
void FUN_00104118(void *, void *, int);
void FUN_00103540(void *, float);
VObj *FUN_001039d8(void *, int, int);
OptionItem *FUN_001026b8(VObj *, int);
void FUN_000ffc3c(void *, int);
void FUN_0010b8cc(ItemExtra *, int, int);
void *FUN_0008d994(int);
void *FUN_001cd804(int);
void FUN_001037c8(void *, int);
void FUN_0022d3f0(OptionLayouter *, bool);
void *FUN_00000bcc(unsigned);
void *FUN_0015dbc8(void *);
void *FUN_0018ff74(void *);
void FUN_002a49d8(void *);
void FUN_0001f21c(int, int);
}

/* Builds the option screen: loads the layout, finds its panes, items and pictures, and makes the objects that the
   screen needs. `shifted` chooses between the two places of the layout (0x0022d3f0). */
OptionLayouter::OptionLayouter(bool shifted) : unkB8(0), unk21c(0), unk220(0)
{
    if (DAT_002f332c) {
        for (int i = 0; i < TABLE_COUNT; i++)
            DAT_0034a318[i] = DAT_002c9b38[i];
        DAT_002f332c = 0;
    }
    FUN_00104118(this, DAT_002f3480, 0);
    FUN_00103540(this, DAT_002f2bd4);
    unk224[0] = 0;
    unk224[1] = 0;
    unk224[2] = 0;
    unk224[3] = 0;
    unk224[4] = 0;
    unk224[5] = 0;
    unk224[6] = 0;
    unk224[7] = 0;
    unk414 = 0;
    unkA4[0] = -1;
    unkA4[1] = -1;
    unkA4[2] = -1;
    unkA4[3] = -1;
    unkA4[4] = -1;
    unkA0 = 1;
    for (int i = 0; i < PANE_COUNT; i++) {
        (panes[i] = FUN_001039d8(this, DAT_002f2bf0[i], 0))->m5(-2);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        Entry *entry = &DAT_002f2fb4[i];
        int pane = entry->idx;
        OptionItem *item = FUN_001026b8(panes[pane], entry->id);
        items[i] = item;
        if (item != 0) {
            FUN_000ffc3c(item, -256);
            entry->out = items[i]->unk24;
        }
    }
    for (int i = 0; i < SUB_COUNT; i++) {
        int item = DAT_002f32fc[i];
        subs[i] = items[item]->child;
        subs[i]->m5(-16);
    }
    unk404 = items[67]->y;
    unk408 = items[68]->y;
    unk40c = items[13]->x;
    unk410 = items[19]->x;
    ItemExtra *extra_obj = static_cast<ItemExtra *>(items[69]->child);
    extra = extra_obj;
    extra_obj->unkD8 = 0;
    extra_obj->unk114 = 1;
    FUN_0010b8cc(extra, unk224[0], 2);
    extra->unk12c = 0;
    extra->m6(100.0f + DAT_002f2bd4);
    FUN_000ffc3c(items[69], -8);
    unk214 = 0;
    if (DAT_003386c8 != 0) {
        void *p = FUN_0008d994(DAT_003386c8);
        unk214 = p;
        FUN_00103540(p, 100000.0f);
    } else if (DAT_0034a114 != 0) {
        void *p = FUN_001cd804(DAT_0034a114);
        unk214 = p;
        FUN_00103540(p, 100000.0f);
        FUN_001037c8(unk214, -1);
    }
    FUN_0022d3f0(this, shifted);
    void *m = FUN_00000bcc(68);
    if (m != 0)
        unk21c = FUN_0015dbc8(m);
    else
        unk21c = m;
    if (!shifted) {
        if (DAT_003415d4 == 0) {
            void *q = FUN_00000bcc(64);
            if (q != 0)
                unk220 = FUN_0018ff74(q);
            else
                unk220 = q;
            FUN_0001f21c(DAT_003386c8, DAT_003415d4);
        }
        if (DAT_0034b350 == 0) {
            void *q = FUN_00000bcc(0xd58);
            if (q != 0)
                FUN_002a49d8(q);
            FUN_0001f21c(DAT_003386c8, DAT_0034b350);
        }
    }
    Start();
}
