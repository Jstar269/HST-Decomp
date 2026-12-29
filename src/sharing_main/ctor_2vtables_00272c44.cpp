/* HSTMATCH module=hstp_trans_main.prx start=0x00272c44 end=0x00272da4 symbol=FUN_00272c44 lang=c++ */
/* Clone of src/eboot/ctor_2vtables_00261e1c.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): typed owner lookup; the slots are indexed; exact match verified; names and types await human review. */
#include "hst/option_panel.h"

extern int DAT_003b264c;
extern int DAT_003b2d3c;
struct OptionContext { char pad00[0x40]; OptionOwner *owner; };
extern OptionContext *DAT_003e1a08;
extern int DAT_003a6988;
extern int DAT_003a69a8;
extern int DAT_003a69b4;
extern int DAT_003a69bc;
extern int DAT_003a69c8;
extern int DAT_003a69d8;
extern int DAT_003a69e8;
extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void *FUN_00109304(void *, void *, int);
extern "C" LayoutElem *FUN_00108124(void *, void *);
extern "C" void FUN_000143b0(void *, void *, unsigned);

class Base {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
};

/* Constructor: builds the option panel from its layout (sets the second vtable after the base). */
extern "C" OptionPanel *FUN_00272c44(OptionPanel *self) {
    FUN_0010873c(self);
    self->vtable = &DAT_003b264c;
    self->unk54 = 0;
    self->confirmed = 0;
    self->cursor = 0;
    self->vtable = &DAT_003b2d3c;
    OptionOwner *owner = DAT_003e1a08->owner;
    self->owner = owner;
    FUN_00109a44(self, &DAT_003a6988, 0);
    self->pane = FUN_00109304(self, &DAT_003a69a8, 0);
    LayoutElem *e = FUN_00108124(self->pane, &DAT_003a69b4);
    CursorWidget *cursor = e->widget;
    self->cursor = cursor;
    cursor->unkd8 = 2;
    cursor->unk114 = 1;
    char buf[0x40];
    for (int i = 0; i < OPTION_SLOT_COUNT; i++) {
        FUN_000143b0(buf, &DAT_003a69bc, i);
        self->slots[i] = FUN_00108124(self->pane, buf);
    }
    self->unk78 = FUN_00108124(self->pane, &DAT_003a69c8);
    self->unk7c = FUN_00108124(self->pane, &DAT_003a69d8);
    LayoutElem *w = FUN_00108124(self->pane, &DAT_003a69e8);
    self->value = w;
    self->base = w->unk24;
    self->page = 1;
    self->confirmed = 0;
    ((Base *)self)->m7();
    return self;
}
