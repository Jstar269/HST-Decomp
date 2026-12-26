/* HSTMATCH module=hstp_trans_main.prx start=0x001f373c end=0x001f3b70 symbol=FUN_001f373c lang=c++ */
/* Reconstruction by an AI agent: port of rank_page_show_001e5524.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"
#include "hst/result_layout.h"

/* Number shown with a row of digit items. */
struct NumberWidget {
    virtual void d0();
    virtual void SetHidden(int);
    u32 *Digit(unsigned i) { return colors[i]; }
    char pad04[0x10 - 4];
    u32 **colors; /* 0x10 colour word of each digit */
    int count;    /* 0x14 */
};

/* Result of the last round of games, kept in the main state. */
struct RankResult {
    char pad00[0x5dc];
    int shown;           /* 0x5dc how many of the parts are visible so far, 1..4 */
    char pad5e0[4];
    float before;        /* 0x5e4 score before the games */
    float gain;          /* 0x5e8 */
    char pad5ec[4];
    float after;         /* 0x5f0 */
    char pad5f4;
    unsigned char isNew; /* 0x5f5 */
};

struct ColorChannels {
    u32 rgb[3];
};

enum { ITEM_AFTER_BIG, ITEM_BEFORE, ITEM_AFTER, ITEM_PLATE, ITEM_TITLE, ITEM_LAST_A, ITEM_LAST_B, ITEM_FRAME };
enum { REF_BEFORE, REF_GAIN, REF_AFTER };

#define SCORE_ZERO 0.01f

extern "C" {
extern int DAT_002d9120[];
extern ColorChannels DAT_003940b4;
void FUN_00105470(PaneItem *, int);
void FUN_001188c4(NumberWidget *, float, int);
int FUN_001ca418(float);
RankResult *FUN_001fc5c8(void);
u32 FUN_00225e04(const ColorChannels *);
}

inline PaneItem *PaneOf(const LayoutItem *item)
{
    return (PaneItem *)item->quad;
}

inline void SetFrame(const LayoutItem *item, int offset)
{
    int frame = item->unk04 + offset;
    PaneItem *pane = PaneOf(item);
    pane->unk24 = frame;
    pane->unk28 = frame;
}

/* Shows the parts of the rank page that are due (rank and score before, the gain, rank and score after) and, when `on`
   is set, the large panel with the new rank. */
extern "C" void FUN_001f373c(ResultRank *self, int on)
{
    float before = FUN_001fc5c8()->before;
    float gain = FUN_001fc5c8()->gain;
    float after = FUN_001fc5c8()->after;
    int isNew = FUN_001fc5c8()->isNew;
    int rankBefore = FUN_001ca418(before);
    int rankAfter = FUN_001ca418(after);
    int frameBefore = DAT_002d9120[rankBefore];
    int frameAfter = DAT_002d9120[rankAfter];
    bool showBefore = false;
    bool showGain = false;
    bool showAfter = false;
    switch (FUN_001fc5c8()->shown) {
    case 1:
        showBefore = true;
        break;
    case 2:
        showBefore = true;
        showGain = true;
        break;
    case 3:
    case 4:
        showBefore = true;
        showGain = true;
        showAfter = true;
        break;
    }
    LayoutItem *item = &self->items[ITEM_BEFORE];
    LayoutRef *ref = &self->refs[REF_BEFORE];
    if (showBefore) {
        FUN_00105470(PaneOf(item), 0);
        SetFrame(item, frameBefore);
        ref->number->SetHidden(0);
        FUN_001188c4(ref->number, before, 0);
    } else {
        FUN_00105470(PaneOf(item), 1);
        FUN_00105470((PaneItem *)ref->res, 1);
    }
    ref = &self->refs[REF_GAIN];
    if (showGain) {
        ref->number->SetHidden(0);
        FUN_001188c4(ref->number, gain, 1);
        ColorChannels words = DAT_003940b4;
        u32 color = gain < 0.0f ? ref->color : FUN_00225e04(&words);
        for (int i = 0; i < ref->number->count; i++)
            *ref->number->Digit(i) = color;
    } else {
        ref->number->SetHidden(1);
    }
    item = &self->items[ITEM_AFTER];
    ref = &self->refs[REF_AFTER];
    if (showAfter) {
        FUN_00105470(PaneOf(item), 0);
        SetFrame(item, frameAfter);
        ref->number->SetHidden(0);
        FUN_001188c4(ref->number, after, 0);
    } else {
        FUN_00105470(PaneOf(item), 1);
        ref->number->SetHidden(1);
    }
    LayoutItem *big = &self->items[ITEM_AFTER_BIG];
    LayoutItem *title = &self->items[ITEM_TITLE];
    LayoutItem *plate = &self->items[ITEM_PLATE];
    LayoutItem *lastA = &self->items[ITEM_LAST_A];
    LayoutItem *lastB = &self->items[ITEM_LAST_B];
    LayoutItem *frame = &self->items[ITEM_FRAME];
    FUN_00105470(PaneOf(big), 1);
    FUN_00105470(PaneOf(title), 1);
    FUN_00105470(PaneOf(plate), 1);
    FUN_00105470(PaneOf(lastA), 1);
    FUN_00105470(PaneOf(lastB), 1);
    FUN_00105470(PaneOf(frame), 1);
    if (on) {
        FUN_00105470(PaneOf(big), 0);
        SetFrame(big, frameAfter);
        if (isNew) {
            FUN_00105470(PaneOf(title), 0);
            SetFrame(title, 0);
            FUN_00105470(PaneOf(plate), 0);
            SetFrame(plate, 0);
        } else {
            FUN_00105470(PaneOf(title), 0);
            SetFrame(title, 1);
            FUN_00105470(PaneOf(plate), 0);
            SetFrame(plate, 1);
        }
        FUN_00105470(PaneOf(frame), 0);
        if (after <= SCORE_ZERO) {
            FUN_00105470(PaneOf(lastA), 0);
            FUN_00105470(PaneOf(lastB), 0);
        }
    }
}
