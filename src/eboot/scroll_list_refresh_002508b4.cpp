/* HSTMATCH module=EBOOT.BIN start=0x002508b4 end=0x00250cb8 symbol=FUN_002508b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/digit_display.h"
#include "hst/scroll_list_obj.h"

struct CharaEntry {
    char pad00[0x68];
    char name[1]; /* 0x68 */
};

/* Rows of the frame table that this screen reads. */
enum { ROW_MARK = 29, ROW_PICK_MARK = 33, ROW_FRAME = 41, ROW_FACE = 57 };
/* Offsets from the first frame of a list row's frame pane. */
enum { FRAME_CURSOR = 0, FRAME_PLAIN = 1, FRAME_EMPTY = 2, FRAME_RIVAL = 4 };

#define FACE_UNKNOWN 19
#define CURSOR_FIRST_ROW 6

extern "C" {
extern unsigned char DAT_002fbef9;
extern unsigned char DAT_002fbefa;
extern DigitConfigRow DAT_002fc4e0[];
int FUN_00250cc4(ScrollListObj *);
CharaEntry *FUN_00193474(int);
int FUN_0016bb98(int, const char *);
void FUN_0010b980(void *, int, int);
void FUN_000ffb3c(PaneItem *, int);
int FUN_00250718(ScrollListObj *, int, int, int);
}

inline void SetFrame(PaneItem *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

inline unsigned char MarksOff(ScrollListObj *self)
{
    return FUN_00250cc4(self) ? DAT_002fbefa : DAT_002fbef9;
}

/* Refreshes the 16 visible rows of the character list (frame and face panes), the mark of the picked entry and the
   two "more" flags. */
extern "C" void FUN_002508b4(ScrollListObj *self)
{
    int id = FUN_00250cc4(self) ? self->items[self->unk300]->id : self->items[self->unk2fc]->id;
    int row = self->row;
    int top = self->top;
    CharaEntry *entry = FUN_00193474(id);
    if (!MarksOff(self)) {
        int kind = FUN_0016bb98(id, entry->name);
        int mark = 0;
        switch (kind) {
        case 1:
            mark = 0;
            break;
        case 3:
            mark = 1;
            break;
        case 2:
            mark = 2;
            break;
        }
        SetFrame(self->mark, DAT_002fc4e0[ROW_MARK].unk08 + mark);
        unsigned char side = FUN_00250cc4(self);
        SetFrame(self->picks[side].mark, mark + DAT_002fc4e0[ROW_PICK_MARK + side * 3].unk08);
    }
    FUN_0010b980(self->cursor, self->row + CURSOR_FIRST_ROW, 0);
    for (int i = 0; i < SCROLL_LIST_ROWS; i++) {
        int index = top + i;
        PaneItem *face = self->faces[i];
        PaneItem *frame = self->frames[i];
        if (index < self->count) {
            ScrollItem *item = self->items[index];
            int itemId = item->id;
            if (item->hidden) {
                FUN_000ffb3c(face, 0);
                SetFrame(face, DAT_002fc4e0[ROW_FACE].unk08 + FACE_UNKNOWN);
                FUN_000ffb3c(frame, 0);
                if (row == i)
                    SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_CURSOR);
                else
                    SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_PLAIN);
            } else if (item->skipped) {
                FUN_000ffb3c(face, 1);
                FUN_000ffb3c(frame, 0);
                SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_EMPTY);
            } else {
                FUN_000ffb3c(face, 0);
                SetFrame(face, DAT_002fc4e0[ROW_FACE].unk08 + itemId);
                if (row == i) {
                    FUN_000ffb3c(frame, 0);
                    SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_CURSOR);
                } else {
                    FUN_000ffb3c(frame, 0);
                    SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_PLAIN);
                }
                if (FUN_00250cc4(self) && self->unk360 == i)
                    SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_RIVAL);
            }
        } else {
            FUN_000ffb3c(face, 1);
            FUN_000ffb3c(frame, 0);
            SetFrame(frame, DAT_002fc4e0[ROW_FRAME].unk08 + FRAME_EMPTY);
        }
    }
    int first = self->top;
    int above = FUN_00250718(self, first, -1, 0);
    int below = FUN_00250718(self, first + SCROLL_LIST_ROWS - 1, 1, 0);
    self->moreAbove = 0;
    self->moreBelow = 0;
    if (self->count <= SCROLL_LIST_ROWS) {
        self->moreAbove = 0;
        self->moreBelow = 0;
    } else if (top <= 0) {
        self->moreAbove = 0;
        self->moreBelow = 1;
    } else if (top + SCROLL_LIST_ROWS >= self->count) {
        self->moreAbove = 1;
        self->moreBelow = 0;
    } else {
        if (first != above)
            self->moreAbove = 1;
        else
            self->moreAbove = 0;
        if (first + SCROLL_LIST_ROWS - 1 != below)
            self->moreBelow = 1;
        else
            self->moreBelow = 0;
    }
}
