/* HSTMATCH module=EBOOT.BIN start=0x001e5524 end=0x001e5958 symbol=FUN_001e5524 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_002c8ce0[];
extern ColorChannels DAT_002ec19c;
void FUN_000ffb3c(PaneItem *, int);
void FUN_0011020c(NumberWidget *, float, int);
int FUN_001bc630(float);
RankResult *FUN_001ee200(void);
u32 FUN_00216e00(const ColorChannels *);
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
extern "C" void FUN_001e5524(ResultRank *self, int on)
{
    float before = FUN_001ee200()->before;
    float gain = FUN_001ee200()->gain;
    float after = FUN_001ee200()->after;
    int isNew = FUN_001ee200()->isNew;
    int rankBefore = FUN_001bc630(before);
    int rankAfter = FUN_001bc630(after);
    int frameBefore = DAT_002c8ce0[rankBefore];
    int frameAfter = DAT_002c8ce0[rankAfter];
    bool showBefore = false;
    bool showGain = false;
    bool showAfter = false;
    switch (FUN_001ee200()->shown) {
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
        FUN_000ffb3c(PaneOf(item), 0);
        SetFrame(item, frameBefore);
        ref->number->SetHidden(0);
        FUN_0011020c(ref->number, before, 0);
    } else {
        FUN_000ffb3c(PaneOf(item), 1);
        FUN_000ffb3c((PaneItem *)ref->res, 1);
    }
    ref = &self->refs[REF_GAIN];
    if (showGain) {
        ref->number->SetHidden(0);
        FUN_0011020c(ref->number, gain, 1);
        ColorChannels words = DAT_002ec19c;
        u32 color = gain < 0.0f ? ref->color : FUN_00216e00(&words);
        for (int i = 0; i < ref->number->count; i++)
            *ref->number->Digit(i) = color;
    } else {
        ref->number->SetHidden(1);
    }
    item = &self->items[ITEM_AFTER];
    ref = &self->refs[REF_AFTER];
    if (showAfter) {
        FUN_000ffb3c(PaneOf(item), 0);
        SetFrame(item, frameAfter);
        ref->number->SetHidden(0);
        FUN_0011020c(ref->number, after, 0);
    } else {
        FUN_000ffb3c(PaneOf(item), 1);
        ref->number->SetHidden(1);
    }
    LayoutItem *big = &self->items[ITEM_AFTER_BIG];
    LayoutItem *title = &self->items[ITEM_TITLE];
    LayoutItem *plate = &self->items[ITEM_PLATE];
    LayoutItem *lastA = &self->items[ITEM_LAST_A];
    LayoutItem *lastB = &self->items[ITEM_LAST_B];
    LayoutItem *frame = &self->items[ITEM_FRAME];
    FUN_000ffb3c(PaneOf(big), 1);
    FUN_000ffb3c(PaneOf(title), 1);
    FUN_000ffb3c(PaneOf(plate), 1);
    FUN_000ffb3c(PaneOf(lastA), 1);
    FUN_000ffb3c(PaneOf(lastB), 1);
    FUN_000ffb3c(PaneOf(frame), 1);
    if (on) {
        FUN_000ffb3c(PaneOf(big), 0);
        SetFrame(big, frameAfter);
        if (isNew) {
            FUN_000ffb3c(PaneOf(title), 0);
            SetFrame(title, 0);
            FUN_000ffb3c(PaneOf(plate), 0);
            SetFrame(plate, 0);
        } else {
            FUN_000ffb3c(PaneOf(title), 0);
            SetFrame(title, 1);
            FUN_000ffb3c(PaneOf(plate), 0);
            SetFrame(plate, 1);
        }
        FUN_000ffb3c(PaneOf(frame), 0);
        if (after <= SCORE_ZERO) {
            FUN_000ffb3c(PaneOf(lastA), 0);
            FUN_000ffb3c(PaneOf(lastB), 0);
        }
    }
}
