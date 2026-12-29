/* The panes that a constructor builds from a layout file (usage, headline, pause, history): the base class with its out-of-line
   constructor, the drawing pane, and the named elements of a layout. C++ only; names provisional. */
#ifndef HST_LAYOUT_PANE_H
#define HST_LAYOUT_PANE_H

struct TintColor {
    float x, y, z, w;
};

/* One drawing pane of a layout. */
struct Pane {
    virtual void f0();
    virtual void Show(int on);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetPriority(int priority);
    char pad004[0xd8 - 4];
    int unkd8;
    char pad0dc[0x114 - 0xdc];
    bool unk114;
    unsigned color;     /* 0x118 */
    char pad11c[4];
    TintColor tint;     /* 0x120 */
    void SetTint(TintColor value) { tint = value; }
};

struct Element {
    int unk00;
    short x;            /* 0x04 */
    short unk06;
    short y;            /* 0x08 */
    char pad0a[0x20 - 0x0a];
    Pane *pane;         /* 0x20 */
    int frame;          /* 0x24 */
};

/* Named element of a layer; the constructor of the pane stores its frame value. */
struct ElementDef {
    int layer;
    const char *name;
    int frame;
};

struct Movie;

/* Base class of the layout panes. */
struct B_00102e38 {
    B_00102e38();
    virtual ~B_00102e38();
    char pad04[0x54 - 4];
};

#endif
