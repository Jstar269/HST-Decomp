/* HSTMATCH module=hstp_trans_main.prx start=0x001eb244 end=0x001eb3b8 symbol=FUN_001eb244 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) of the debug version of src/eboot/screen_ctor_menu_001dd0a4.cpp; MATCH-PENDING matching idiom: the loops count in longs, and the handle is read back through a const accessor (a direct read keeps the slot address in a register); exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The screen object built here. */
struct MenuScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x50];
    int layer[3];            /* 0x54 layers loaded from the layout */
    LayoutPart *part[11];    /* 0x60 */
    int unk8c;               /* 0x8c */
    LayoutPart *const &PartAt(long index) const { return part[index]; }
    LayoutPart *Part(int index) const { return part[index]; }
    void SetPart(int index, LayoutPart *value) { part[index] = value; }
};

static inline LayoutPart *PartOf(const MenuScreen *screen, int index) { return screen->part[index]; }

extern "C" {
extern char DAT_003b272c[];
extern char DAT_003938cc[];
extern float DAT_003937bc;
extern const char *DAT_003937e0[3];
extern PartDesc DAT_00393848[11];
extern int DAT_003e1f60;
void FUN_0010873c(MenuScreen *);
void FUN_00109a44(MenuScreen *, const char *, int);
void FUN_00108e6c(MenuScreen *, float);
int FUN_00109304(MenuScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
void FUN_00105570(LayoutPart *, int);
int FUN_00100fb0(int);
}

extern "C" {
void FUN_001eb3b8(const char *, ...);
extern const char DAT_003938fc[], DAT_00393934[]; /* the message and the file of an assertion */
extern const char DAT_00393928[], DAT_00393948[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_001eb3b8(DAT_003938fc, text, DAT_00393934, line); for (;;) {} }

/* The handle of one of the screen's parts. */
static inline int HandleOfPart(const MenuScreen *screen, long index) { return screen->part[index]->handle; }

/* Constructor: loads the layout and its three layers, looks up the eleven parts and tints each one,
   records their handles in the part table and reads the value kept at 0x8c. */
extern "C" MenuScreen *FUN_001eb244(MenuScreen *self)
{
    long i;
    long k;
    const char **name;
    PartDesc *desc;

    FUN_0010873c(self);
    self->vtable = DAT_003b272c;
    FUN_00109a44(self, DAT_003938cc, 0);
    FUN_00108e6c(self, DAT_003937bc);
    for (i = 0, name = DAT_003937e0; i < 3; name++, i++) {
        int layer = FUN_00109304(self, *name, 0);
        self->layer[i] = layer;
        ASSERT(layer != 0, DAT_00393928, 133);
    }
    for (k = 0, desc = DAT_00393848; k < 11; k++, desc++) {
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[k] = part;
        ASSERT(self->part[k] != 0, DAT_00393948, 138);
        FUN_00105570(part, -256);
        desc->handle = HandleOfPart(self, k);
    }
    self->unk8c = FUN_00100fb0(DAT_003e1f60);
    return self;
}
