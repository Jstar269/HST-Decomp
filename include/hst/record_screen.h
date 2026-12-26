/* The player record screen (data/menu/status/status.lay) as its loader fills it. C++ only. The pages that draw it still carry
   their own views: record_screen_change_page, record_page_update, rank_page_update, hst/range_screen.h. */
#ifndef HST_RECORD_SCREEN_H
#define HST_RECORD_SCREEN_H

enum { RECORD_GROUPS = 9, RECORD_ITEMS = 203, RECORD_TEXTS = 14, RECORD_NUMBERS = 21 };

struct RecordSprite {
    int unk00;
    short x0, y0, x1, y1;           /* 0x04 */
    short Width() const { return x1 - x0; }
    short Height() const { return y1 - y0; }
};

/* Named group of the layout. */
struct RecordGroup {
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void SetArea(int index, short x0, short y0, short x1, short y1);
    char pad04[0x60 - 4];
    float x, y;                     /* 0x60 */
};

struct RecordTabs {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void SetOrder(int order);
    virtual void SetDepth(float depth);
    char pad04[0xd8 - 4];
    int step;                       /* 0xd8 */
    char paddc[0x114 - 0xdc];
    unsigned char restart;          /* 0x114 */
    void Rewind() { step = 0; restart = 1; }
};

struct RecordItem {
    RecordSprite *sprite;
    char pad04[0x10];
};

struct RecordLabel {
    RecordSprite *sprite;
    int text;
    int color;
};

/* Size and place of the quad grid. */
struct RecordGrid {
    int unk00;
    int width, height;              /* 0x04 */
    int unk0c, unk10;
    int x, y;                       /* 0x14 */
    void Set(int left, int top, int w, int h)
    {
        unk0c = 0;
        unk10 = 0;
        x = left;
        y = top;
        width = w;
        height = h;
    }
};

struct MenuPage;
struct MenuHelp;

struct RecordScreen {
    void *vtbl;
    MenuPage *page;                 /* 0x0004 */
    RecordGroup *group[RECORD_GROUPS]; /* 0x0008 */
    RecordItem item[RECORD_ITEMS];  /* 0x002c */
    RecordLabel text[RECORD_TEXTS]; /* 0x1008 */
    RecordLabel number[RECORD_NUMBERS]; /* 0x10b0 */
    RecordLabel calendar;           /* 0x11ac */
    RecordTabs *tabs;               /* 0x11b8 */
    void *bar;                      /* 0x11bc */
    char pad11c0[0x14c0 - 0x11c0];
    RecordGrid *grid;               /* 0x14c0 */
    char pad14c4[0x174c - 0x14c4];
    int gaugeWidth;                 /* 0x174c */
    MenuHelp *help;                 /* 0x1750 */
};

#endif
