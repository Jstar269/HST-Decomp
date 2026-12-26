/* HSTMATCH module=hstp_trans_main.prx start=0x00260c08 end=0x0026100c symbol=FUN_00260c08 lang=c++ */
/* Reconstruction by an AI agent: port of scroll_list_refresh_002508b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003a490d;
extern unsigned char DAT_003a490e;
extern DigitConfigRow DAT_003a4fd4[];
int FUN_00261018(ScrollListObj *);
CharaEntry *FUN_0019fc84(int);
int FUN_00177d88(int, const char *);
void FUN_00111b58(void *, int, int);
void FUN_00105470(PaneItem *, int);
int FUN_00260a6c(ScrollListObj *, int, int, int);
}

inline void SetFrame(PaneItem *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

inline unsigned char MarksOff(ScrollListObj *self)
{
    return FUN_00261018(self) ? DAT_003a490e : DAT_003a490d;
}

/* Refreshes the 16 visible rows of the character list (frame and face panes), the mark of the picked entry and the
   two "more" flags. */
extern "C" void FUN_00260c08(ScrollListObj *self)
{
    int id = FUN_00261018(self) ? self->items[self->unk300]->id : self->items[self->unk2fc]->id;
    int row = self->row;
    int top = self->top;
    CharaEntry *entry = FUN_0019fc84(id);
    if (!MarksOff(self)) {
        int kind = FUN_00177d88(id, entry->name);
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
        SetFrame(self->mark, DAT_003a4fd4[ROW_MARK].unk08 + mark);
        unsigned char side = FUN_00261018(self);
        SetFrame(self->picks[side].mark, mark + DAT_003a4fd4[ROW_PICK_MARK + side * 3].unk08);
    }
    FUN_00111b58(self->cursor, self->row + CURSOR_FIRST_ROW, 0);
    for (int i = 0; i < SCROLL_LIST_ROWS; i++) {
        int index = top + i;
        PaneItem *face = self->faces[i];
        PaneItem *frame = self->frames[i];
        if (index < self->count) {
            ScrollItem *item = self->items[index];
            int itemId = item->id;
            if (item->hidden) {
                FUN_00105470(face, 0);
                SetFrame(face, DAT_003a4fd4[ROW_FACE].unk08 + FACE_UNKNOWN);
                FUN_00105470(frame, 0);
                if (row == i)
                    SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_CURSOR);
                else
                    SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_PLAIN);
            } else if (item->skipped) {
                FUN_00105470(face, 1);
                FUN_00105470(frame, 0);
                SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_EMPTY);
            } else {
                FUN_00105470(face, 0);
                SetFrame(face, DAT_003a4fd4[ROW_FACE].unk08 + itemId);
                if (row == i) {
                    FUN_00105470(frame, 0);
                    SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_CURSOR);
                } else {
                    FUN_00105470(frame, 0);
                    SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_PLAIN);
                }
                if (FUN_00261018(self) && self->unk360 == i)
                    SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_RIVAL);
            }
        } else {
            FUN_00105470(face, 1);
            FUN_00105470(frame, 0);
            SetFrame(frame, DAT_003a4fd4[ROW_FRAME].unk08 + FRAME_EMPTY);
        }
    }
    int first = self->top;
    int above = FUN_00260a6c(self, first, -1, 0);
    int below = FUN_00260a6c(self, first + SCROLL_LIST_ROWS - 1, 1, 0);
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
