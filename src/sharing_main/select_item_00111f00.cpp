/* HSTMATCH module=hstp_trans_main.prx start=0x00111f00 end=0x001124f4 symbol=FUN_00111f00 lang=c++ */
/* Reconstruction by an AI agent: port of select_item_00111f00.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/event_cam.h"
#include "hst/mode_list.h"
#include "hst/pad_state.h"

extern "C" void FUN_00110f4c(...);
extern "C" const char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d0090, DAT_002d005c, DAT_002d0050, line); for (;;) {} } } while (0)

enum {
    Up = 0x10,
    Right = 0x20,
    Down = 0x40,
    Left = 0x80,
    Confirm = 0x2000,
    RepeatInterval = 2,
    RepeatDelay = 9,
    KeepMode = 3
};

/* The selection handler also reads the flag and mode in the record tail. */
struct SelectionRecord {
    short x;
    short y;
    u8 disabled;
    u8 pad05[3];
    int mode;
};

/* The interactive list dispatches a hook through the virtual table at its head. */
struct ItemSelector {
    virtual void v08();
    virtual void v0c();
    virtual void v10(int);

    char pad04[0x10 - 4];
    EvCamFlags **item;
    int count;
    char pad18[0xd0 - 0x18];
    unsigned frame;
    int first;
    int orientation;
    int cursor;
    int start;
    int last;
    u8 confirmed;
    u8 rejected;
    u8 moved;
    char padeb;
    short x;
    short y;
    unsigned repeatPrevious[2];
    unsigned repeatNext[2];
    char pad100[0x114 - 0x100];
    u8 snap;
    char pad115[3];
    int mode;
    short originX;
    short originY;
    SelectionRecord *records;
    char pad124[8];
    u8 wrap;
    u8 unk12d;
};

extern EvCamHost *DAT_003ea8ec;
extern PadState *DAT_003751d4;
extern "C" int FUN_0001e6b0(PadState *, unsigned *, unsigned, int, unsigned);
extern "C" void FUN_0001de88(PadState *, unsigned, int);
extern "C" void FUN_0001dc34(PadState *, int);
extern "C" void FUN_001114d8(ItemSelector *);

/* Checked element access of a sprite list (an object with item and count). */
template <class T>
static inline EvCamFlags *GetSprite(T *list, int index)
{
    HST_ASSERT(index >= 0 && index < list->count, 1019);
    return list->item[index];
}

static inline bool ConfirmEdge()
{
    return !DAT_003751d4->byte8b.st1;
}

static inline SelectionRecord *Current(ItemSelector *list, int start)
{
    return &list->records[list->cursor + start];
}

/* Each direction has a button mask followed by its corresponding stick mask. */
static inline void SetDirection(unsigned *keys, unsigned direction)
{
    *keys++ = direction;
    *keys = direction << 12;
}

static inline void MarkDirection(const unsigned *keys)
{
    FUN_0001de88(DAT_003751d4, keys[0], 1);
    FUN_0001de88(DAT_003751d4, keys[1], 1);
}

extern "C" void FUN_00111f00(ItemSelector *self)
{
    if (self->unk12d) {
        if ((GetSprite(DAT_003ea8ec->sub, 0)->flags & MODE_ITEM_LOCKED) != 0) {
            self->v10(0);
        } else {
            self->v10(1);
            return;
        }
    }
    self->moved = 0;
    self->rejected = 0;

    EvCamFlags *item;
    int first = self->first;
    switch (self->mode) {
    case 1:
        item = GetSprite(self, first);
        break;
    case 2: {
        int index = first + 2;
        item = GetSprite(self, index);
        break;
    }
    case 0:
    default: {
        int index = first + 1;
        item = GetSprite(self, index);
        break;
    }
    }
    if ((item->flags & MODE_ITEM_LOCKED) != 0) {
        self->snap = 1;
        return;
    }

    int start = self->start;
    int count = self->last - start + 1;
    if (self->orientation != 0) {
        unsigned previous[2];
        unsigned next[2];
        if (self->orientation == 1) {
            SetDirection(previous, Left);
            SetDirection(next, Right);
        } else {
            SetDirection(previous, Up);
            SetDirection(next, Down);
        }

        if (FUN_0001e6b0(DAT_003751d4, self->repeatPrevious, previous[0], RepeatInterval, RepeatDelay) && count > 1) {
            if (self->wrap) {
                self->cursor = (self->cursor - 1 + count) % count;
                self->moved = 1;
            } else if (self->cursor > 0) {
                --self->cursor;
                self->moved = 1;
            }
            if (self->cursor == 0) {
                MarkDirection(previous);
            }
            if (self->moved)
                self->frame = self->orientation == 1 ? 3 : 0;
        } else if (FUN_0001e6b0(DAT_003751d4, self->repeatNext, next[0], RepeatInterval, RepeatDelay) && count > 1) {
            if (self->wrap) {
                self->cursor = (self->cursor + 1) % count;
                self->moved = 1;
            } else if (self->cursor < count - 1) {
                ++self->cursor;
                self->moved = 1;
            }
            if (self->cursor == count - 1) {
                MarkDirection(next);
            }
            if (self->moved)
                self->frame = self->orientation == 1 ? 3 : 0;
        } else if (ConfirmEdge()) {
            if (Current(self, start)->disabled) {
                self->rejected = 1;
            } else {
                self->frame = self->orientation == 1 ? 3 : 0;
                self->confirmed = 1;
                FUN_0001dc34(DAT_003751d4, Confirm);
                FUN_0001de88(DAT_003751d4, Confirm, 1);
            }
        }
    }

    if (Current(self, start)->mode != KeepMode)
        self->mode = Current(self, start)->mode;

    if (self->snap) {
        self->snap = 0;
        self->x = self->originX + Current(self, start)->x;
        self->y = self->originY + Current(self, start)->y;
    } else {
        /* Each coordinate is halved separately, preserving integer rounding. */
        self->x = self->x / 2 + (self->originX + Current(self, start)->x) / 2;
        self->y = self->y / 2 + (self->originY + Current(self, start)->y) / 2;
    }
    FUN_001114d8(self);
    ++self->frame;
}
