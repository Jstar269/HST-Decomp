/* HSTMATCH module=hstp_trans_main.prx start=0x001dfa08 end=0x001dfc70 symbol=FUN_001dfa08 lang=c++ */
/* Clone of src/eboot/show_pair_items_001d1c04.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/pair_items_obj.h"
struct Helper {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void reset();
    char pad04[216];
    int selected;
};
struct Rect { int id; short l, t, r, b; };
struct Part { char pad[96]; float x; };
struct Panel {
    virtual void m0();
    virtual void m1();
    virtual void update();
    char pad04[80];
    u8 shown, flag;
    Helper *helper;
    int state;
    char pad60[12];
    Rect *items[PAIR_ITEM_COUNT];
    short x[2], y[2];
    float scale[2];
};
extern "C" {
    extern void *DAT_003751d4;
    void FUN_00108e6c(void *, float);
    void FUN_001090f4(void *, int);
    void FUN_0001dc34(void *, int);
    void FUN_0001de88(void *, int, int);
    void FUN_00108f54(void *, int);
    void FUN_001055d8(void *);
    void FUN_001df9f4(void *);
    short FUN_001e4030(void *);
    void FUN_001dfd98(void *, short);
    Part *FUN_001dfd84(void *, int);
    void FUN_00108dac(void *);
}
inline short span(const short &a, const short &b)
{
    return b - a;
}

inline void center(short &a, short &b, short mid)
{
    short next = mid - span(a, b) / 2;
    short delta = next - a;
    a = next;
    b += delta;
}

static inline void position(Rect *r, short x, short y)
{
    center(r->l, r->r, x);
    center(r->t, r->b, y);
}

extern "C" void FUN_001dfa08(Panel *p)
{
    FUN_00108e6c(p, 1010.0f);
    FUN_001090f4(p, -1);
    FUN_0001dc34(DAT_003751d4, 8192);
    FUN_0001de88(DAT_003751d4, 8192, 1);
    if (p->helper)
        p->helper->reset();
    p->shown = 1;
    p->flag = 0;
    FUN_00108f54(p, 0);
    p->update();
    int selected = p->helper->selected;
    for (unsigned i = 0; i < PAIR_ITEM_COUNT; ++i) {
        FUN_001055d8(p->items[i]);
        float scale = i == selected ? 1.0f : 0.85f;
        p->scale[i] = scale;
        Rect *r = p->items[i];
        r->l *= scale;
        r->r *= scale;
        r->t *= scale;
        r->b *= scale;
        position(p->items[i], p->x[i], p->y[i]);
    }
    p->state = 0;
    FUN_001df9f4(p->helper);
    FUN_001dfd98(p->items[1], FUN_001e4030(p->items[0]));
    FUN_001dfd84(p, 0)->x = -480.0f;
    FUN_00108dac(p);
}
