/* HSTMATCH module=hstp_trans_main.prx start=0x0023ced0 end=0x0023d350 symbol=__ct__14OptionLayouterFb lang=c++ */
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
extern unsigned char DAT_0039bbf0;
extern int DAT_003f3648[TABLE_COUNT];
extern int DAT_002da0f8[TABLE_COUNT];
extern char DAT_0039bd44[];
extern float DAT_0039b498;
extern int DAT_0039b4b4[PANE_COUNT];
extern Entry DAT_0039b878[ITEM_COUNT];
extern int DAT_0039bbc0[SUB_COUNT];
extern int DAT_003e1a08;
extern int DAT_003f344c;
extern int DAT_003ea914;
extern int DAT_003f469c;
void FUN_00109a44(void *, void *, int);
void FUN_00108e6c(void *, float);
VObj *FUN_00109304(void *, int, int);
OptionItem *FUN_00108124(VObj *, int);
void FUN_00105570(void *, int);
void FUN_00111aa4(ItemExtra *, int, int);
void *FUN_0008f170(int);
void *FUN_001dbee0(int);
void FUN_001090f4(void *, int);
void FUN_0023d4f0(OptionLayouter *, bool);
void *FUN_00000bcc(unsigned);
void *FUN_0016a154(void *);
void *FUN_0019c784(void *);
void FUN_002b4168(void *);
void FUN_0001ef34(int, int);
}

/* Builds the option screen: loads the layout, finds its panes, items and pictures, and makes the objects that the
   screen needs. `shifted` chooses between the two places of the layout (0x0023d4f0). */
OptionLayouter::OptionLayouter(bool shifted) : unkB8(0), unk21c(0), unk220(0)
{
    if (DAT_0039bbf0) {
        for (int i = 0; i < TABLE_COUNT; i++)
            DAT_003f3648[i] = DAT_002da0f8[i];
        DAT_0039bbf0 = 0;
    }
    FUN_00109a44(this, DAT_0039bd44, 0);
    FUN_00108e6c(this, DAT_0039b498);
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
        (panes[i] = FUN_00109304(this, DAT_0039b4b4[i], 0))->m5(-2);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        Entry *entry = &DAT_0039b878[i];
        int pane = entry->idx;
        OptionItem *item = FUN_00108124(panes[pane], entry->id);
        items[i] = item;
        if (item != 0) {
            FUN_00105570(item, -256);
            entry->out = items[i]->unk24;
        }
    }
    for (int i = 0; i < SUB_COUNT; i++) {
        int item = DAT_0039bbc0[i];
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
    FUN_00111aa4(extra, unk224[0], 2);
    extra->unk12c = 0;
    extra->m6(100.0f + DAT_0039b498);
    FUN_00105570(items[69], -8);
    unk214 = 0;
    if (DAT_003e1a08 != 0) {
        void *p = FUN_0008f170(DAT_003e1a08);
        unk214 = p;
        FUN_00108e6c(p, 100000.0f);
    } else if (DAT_003f344c != 0) {
        void *p = FUN_001dbee0(DAT_003f344c);
        unk214 = p;
        FUN_00108e6c(p, 100000.0f);
        FUN_001090f4(unk214, -1);
    }
    FUN_0023d4f0(this, shifted);
    void *m = FUN_00000bcc(68);
    if (m != 0)
        unk21c = FUN_0016a154(m);
    else
        unk21c = m;
    if (!shifted) {
        if (DAT_003ea914 == 0) {
            void *q = FUN_00000bcc(64);
            if (q != 0)
                unk220 = FUN_0019c784(q);
            else
                unk220 = q;
            FUN_0001ef34(DAT_003e1a08, DAT_003ea914);
        }
        if (DAT_003f469c == 0) {
            void *q = FUN_00000bcc(0xd58);
            if (q != 0)
                FUN_002b4168(q);
            FUN_0001ef34(DAT_003e1a08, DAT_003f469c);
        }
    }
    Start();
}
