/* HSTMATCH module=EBOOT.BIN start=0x0010bc70 end=0x0010c17c symbol=FUN_0010bc70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, revising the dsn4 and prior lane drafts; exact match verified; names and types await human review. */
#include "hst/event_cam.h"
#include "hst/mode_list.h"
#include "hst/pad_state.h"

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
    ModeItem **items;
    char pad14[0xd0 - 0x14];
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

extern EvCamHost *DAT_003415ac;
extern PadState *DAT_002cfc8c;
extern "C" int FUN_0001ea64(PadState *, unsigned *, unsigned, int, unsigned);
extern "C" void FUN_0001e23c(PadState *, unsigned, int);
extern "C" void FUN_0001dfe8(PadState *, int);
extern "C" void FUN_0010b3cc(ItemSelector *);

static inline bool ConfirmEdge()
{
    return !DAT_002cfc8c->byte8b.st1;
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
    FUN_0001e23c(DAT_002cfc8c, keys[0], 1);
    FUN_0001e23c(DAT_002cfc8c, keys[1], 1);
}

extern "C" void FUN_0010bc70(ItemSelector *self)
{
    if (self->unk12d) {
        if ((DAT_003415ac->sub->item[0]->flags & MODE_ITEM_LOCKED) != 0) {
            self->v10(0);
        } else {
            self->v10(1);
            return;
        }
    }
    self->moved = 0;
    self->rejected = 0;

    ModeItem *item;
    int first = self->first;
    switch (self->mode) {
    case 1:
        item = self->items[first];
        break;
    case 2: {
        int index = first + 2;
        item = self->items[index];
        break;
    }
    case 0:
    default: {
        int index = first + 1;
        item = self->items[index];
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

        if (FUN_0001ea64(DAT_002cfc8c, self->repeatPrevious, previous[0], RepeatInterval, RepeatDelay) && count > 1) {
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
        } else if (FUN_0001ea64(DAT_002cfc8c, self->repeatNext, next[0], RepeatInterval, RepeatDelay) && count > 1) {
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
                FUN_0001dfe8(DAT_002cfc8c, Confirm);
                FUN_0001e23c(DAT_002cfc8c, Confirm, 1);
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
    FUN_0010b3cc(self);
    ++self->frame;
}
