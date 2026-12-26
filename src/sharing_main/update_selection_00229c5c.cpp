/* HSTMATCH module=hstp_trans_main.prx start=0x00229c5c end=0x00229f34 symbol=FUN_00229c5c lang=c++ */
/* Reconstruction by an AI agent: port of update_selection_0021a744.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
extern "C" void FUN_00229f34(const char *, ...);

#include "hst/types.h"
#include "hst/selection_menu.h"

/* Config byte with a 2-bit field at bits 2..3 (read as signed). */
struct ConfigBits {
    char pad[0x8b];
    signed char unk8b;
};

/* Chain of records reached from the global at DAT_003ea8ec; the last holds a halfword of flags. */
struct FlagRec {
    unsigned short pad[7];
    unsigned short flags;  /* 0x0e */
};

struct ChainC {
    FlagRec *rec;          /* 0x00 */
};

struct ChainB {
    char pad[0x10];
    ChainC *unk10;
    int count;         /* 0x10 */
};

struct ChainA {
    char pad[0x54];
    ChainB *unk54;         /* 0x54 */
};

/* Virtual interface of the menu's text object. */
struct TextObj {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
};

extern "C" {
extern ConfigBits *DAT_003751d4;
extern void *DAT_00397f0c[];
extern ChainA *DAT_003ea8ec;
extern int DAT_003eaad8;

bool FUN_0020c850(void *, int, int);
void FUN_001bfc3c(void *, int);
void FUN_00111b58(void *, int, int);
void *FUN_0020d1e0(int, int, void *);
void FUN_0011988c(void *, void *, int);
void FUN_00105470(void *, int);
void FUN_00108a2c(void *);
}

/* Moves the cursor from the two input tests (wrapping at count), refreshes the slot widgets and the text. */
extern "C" void FUN_00229c5c(SelectionMenu *self)
{
    int prev_cursor = self->cursor;
    bool backward = FUN_0020c850(&self->unk10c, 16, 0);
    bool forward = FUN_0020c850(&self->unk110, 64, 0);

    if (backward) {
        int next = self->cursor - 1;
        self->cursor = next;
        if (next < 0) {
            self->cursor = self->count - 1;
        } else if (next == 0) {
            self->unk10c = -1;
        }
    } else if (forward) {
        int next = self->cursor + 1;
        self->cursor = next;
        if (next >= self->count) {
            self->cursor = 0;
        } else if (next == self->count - 1) {
            self->unk110 = -1;
        }
    } else {
        if ((((int)DAT_003751d4->unk8b << 28) >> 30 == 0) && self->unk54 == 0) {
            self->unk54 = 1;
            FUN_001bfc3c(&DAT_003eaad8, 3);
        }
    }

    if (prev_cursor != self->cursor) {
        FUN_001bfc3c(&DAT_003eaad8, 1);
        FUN_00111b58(self->unke4, self->cursor, 0);
        if (self->text != 0) {
            void *item_str = FUN_0020d1e0(18, 33, DAT_00397f0c[self->item[self->cursor]]);
            FUN_0011988c(self->text, item_str, 0);
        }
    }

    /* Three passes over the slots; the later passes count i from SELECTION_SLOT_COUNT and 2x that
       (the slot is i minus the pass start), which is the form that compiles to retail. */
    for (int i = 0; i <= SELECTION_SLOT_COUNT - 1; i++) {
        if (self->item[i] != SELECTION_ITEM_NONE) {
            FUN_00105470(self->unk64[i], i == self->cursor);
        } else {
            FUN_00105470(self->unk64[i], 1);
        }
    }

    for (int i = SELECTION_SLOT_COUNT; i <= 2 * SELECTION_SLOT_COUNT - 1; i++) {
        if (self->item[i - SELECTION_SLOT_COUNT] != SELECTION_ITEM_NONE) {
            FUN_00105470(self->unk80[i - SELECTION_SLOT_COUNT], (i - SELECTION_SLOT_COUNT) != self->cursor);
        } else {
            FUN_00105470(self->unk80[i - SELECTION_SLOT_COUNT], 1);
        }
    }

    for (int i = 2 * SELECTION_SLOT_COUNT; i <= 3 * SELECTION_SLOT_COUNT - 1; i++) {
        FUN_00105470(self->unk9c[i - 2 * SELECTION_SLOT_COUNT], (i - 2 * SELECTION_SLOT_COUNT) != self->cursor);
    }

    if (!(DAT_003ea8ec->unk54->count > 0)) { FUN_00229f34(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019); for (;;) {} }
    FUN_00105470(self->unkbc, ((DAT_003ea8ec->unk54->unk10->rec->flags & 3) != 0) ^ 1);

    if (self->text != 0) {
        ((TextObj *)self->text)->Method2();
    }

    FUN_00108a2c(self);
}
