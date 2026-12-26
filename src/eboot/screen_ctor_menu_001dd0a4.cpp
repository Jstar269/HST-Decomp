/* HSTMATCH module=EBOOT.BIN start=0x001dd0a4 end=0x001dd1c0 symbol=FUN_001dd0a4 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/menu_result_ctor_001dd0a4.cpp, restructured; MATCH-PENDING matching idiom: the loops count in longs, and the handle is read back through a const accessor (a direct read keeps the slot address in a register); exact match verified; names and types await human review. */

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
extern char DAT_00309460[];
extern char DAT_002eba1c[];
extern float DAT_002eb90c;
extern const char *DAT_002eb930[3];
extern PartDesc DAT_002eb998[11];
extern int DAT_00338c20;
void FUN_00102e38(MenuScreen *);
void FUN_00104118(MenuScreen *, const char *, int);
void FUN_00103540(MenuScreen *, float);
int FUN_001039d8(MenuScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
void FUN_000ffc3c(LayoutPart *, int);
int FUN_000fb874(int);
}

/* The handle of one of the screen's parts. */
static inline int HandleOfPart(const MenuScreen *screen, long index) { return screen->part[index]->handle; }

/* Constructor: loads the layout and its three layers, looks up the eleven parts and tints each one,
   records their handles in the part table and reads the value kept at 0x8c. */
extern "C" MenuScreen *FUN_001dd0a4(MenuScreen *self)
{
    long i;
    long k;
    const char **name;
    PartDesc *desc;

    FUN_00102e38(self);
    self->vtable = DAT_00309460;
    FUN_00104118(self, DAT_002eba1c, 0);
    FUN_00103540(self, DAT_002eb90c);
    for (i = 0, name = DAT_002eb930; i < 3; name++, i++) {
        self->layer[i] = FUN_001039d8(self, *name, 0);
    }
    for (k = 0, desc = DAT_002eb998; k < 11; k++, desc++) {
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[k] = part;
        FUN_000ffc3c(part, -256);
        desc->handle = HandleOfPart(self, k);
    }
    self->unk8c = FUN_000fb874(DAT_00338c20);
    return self;
}
