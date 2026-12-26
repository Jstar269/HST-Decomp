/* HSTMATCH module=EBOOT.BIN start=0x001e7d70 end=0x001e8424 symbol=FUN_001e7d70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"
#include "hst/layout_list.h"

/* Layout part of the page; slot 1 hides (1) or shows (0) it. */
struct PagePart {
    virtual void d0();
    virtual void SetHidden(int);
};

/* Items of the score page. */
enum {
    ITEM_UNIT = 1,
    ITEM_NOTICE = 2,
    ITEM_TITLE = 4,
    ITEM_NOW_ICON = 5,
    ITEM_NOW_EXTRA = 6,
    ITEM_NOW_DIGITS = 7,
    ITEM_NOW_UNIT = 10,
    ITEM_BEST_EXTRA = 11,
    ITEM_BEST_TITLE = 14,
    ITEM_BEST_ICON = 15,
    ITEM_BEST_NONE = 16,
    ITEM_BEST_DIGITS = 17,
    ITEM_BEST_UNIT = 20,
    PAGE_ITEMS = 21
};

enum { SCORE_DIGITS = 3 };

struct ScorePage {
    char pad0000[0x25bc];
    PagePart *plate;             /* 0x25bc */
    PagePart *frame;             /* 0x25c0 */
    PagePart *notice;            /* 0x25c4 */
    char pad25c8[8];
    LayoutItem items[PAGE_ITEMS]; /* 0x25d0 */
};

/* Result of the last score game, kept in the main state. */
struct ScoreResult {
    char pad0000[0x81ac];
    unsigned char hasPlate;      /* 0x81ac */
    unsigned char newBest;       /* 0x81ad */
    unsigned char showScore;     /* 0x81ae */
    unsigned char noBest;        /* 0x81af */
    unsigned char showNotice;    /* 0x81b0 */
    char pad81b1[3];
    int nowIcon;                 /* 0x81b4 */
    int bestIcon;                /* 0x81b8 */
    int now;                     /* 0x81bc */
    int best;                    /* 0x81c0 */
    unsigned char markNow;       /* 0x81c4 */
    unsigned char markBest;      /* 0x81c5 */
};

extern "C" {
void FUN_000ffb3c(PaneItem *, int);
void FUN_000ffc70(PaneItem *, u32);
ScoreResult *FUN_001ee200(void);
u32 FUN_00218bf4(void);
extern const char DAT_002ec1b0[], DAT_002ec1b8[];
void FUN_001e4b20(const char *, ...);
}

inline PaneItem *PaneOf(const LayoutItem *item)
{
    return (PaneItem *)item->quad;
}

inline void SetFrame(const LayoutItem *item, int offset)
{
    PaneItem *pane = PaneOf(item);
    pane->unk24 = pane->unk28 + offset;
}

/* Shows a number with leading blanks; the last digit is always visible. */
inline void ShowNumber(LayoutItem *digits, int value, u32 color)
{
    int unit = 100;
    int started = 0;
    for (int i = 0; i < SCORE_DIGITS; i++) {
        int digit = value / unit;
        if (i == SCORE_DIGITS - 1) {
            FUN_000ffb3c(PaneOf(&digits[i]), 0);
            SetFrame(&digits[i], digit);
            FUN_000ffc70(PaneOf(&digits[i]), color);
        } else if (!started && digit == 0) {
            FUN_000ffb3c(PaneOf(&digits[i]), 1);
        } else {
            FUN_000ffb3c(PaneOf(&digits[i]), 0);
            SetFrame(&digits[i], digit);
            FUN_000ffc70(PaneOf(&digits[i]), color);
            started = 1;
        }
        value %= unit;
        unit /= 10;
    }
}

/* Shows the page of the score game: the points now, the best points and the notice of a new best. */
extern "C" void FUN_001e7d70(ScorePage *self, int checkBest, unsigned char allowNotice)
{
    FUN_001ee200();
    unsigned char hasPlate = FUN_001ee200()->hasPlate;
    unsigned char newBest = 0;
    unsigned char showScore = FUN_001ee200()->showScore;
    unsigned char noBest = FUN_001ee200()->noBest;
    unsigned char showNotice = FUN_001ee200()->showNotice;
    int nowIcon = FUN_001ee200()->nowIcon;
    int bestIcon = FUN_001ee200()->bestIcon;
    int now = FUN_001ee200()->now;
    int best = FUN_001ee200()->best;
    unsigned char markNow = FUN_001ee200()->markNow;
    unsigned char markBest = FUN_001ee200()->markBest;
    if (checkBest && !noBest && FUN_001ee200()->newBest)
        newBest = FUN_001ee200()->newBest;
    PagePart **notice = &self->notice;
    PagePart **plate = &self->plate;
    LayoutItem *unit = &self->items[ITEM_UNIT];
    LayoutItem *noticeText = &self->items[ITEM_NOTICE];
    LayoutItem *title = &self->items[ITEM_TITLE];
    LayoutItem *nowIconItem = &self->items[ITEM_NOW_ICON];
    LayoutItem *nowDigits = &self->items[ITEM_NOW_DIGITS];
    LayoutItem *nowUnit = &self->items[ITEM_NOW_UNIT];
    LayoutItem *bestTitle = &self->items[ITEM_BEST_TITLE];
    LayoutItem *bestIconItem = &self->items[ITEM_BEST_ICON];
    LayoutItem *bestDigits = &self->items[ITEM_BEST_DIGITS];
    LayoutItem *bestUnit = &self->items[ITEM_BEST_UNIT];
    LayoutItem *bestNone = &self->items[ITEM_BEST_NONE];
    self->frame->SetHidden(1);
    (*notice)->SetHidden(1);
    (*plate)->SetHidden(1);
    FUN_000ffb3c(PaneOf(&self->items[ITEM_NOW_EXTRA]), 1);
    FUN_000ffb3c(PaneOf(&self->items[ITEM_BEST_EXTRA]), 1);
    FUN_000ffb3c(PaneOf(nowIconItem), 1);
    FUN_000ffb3c(PaneOf(bestIconItem), 1);
    for (int i = 0; i < SCORE_DIGITS; i++) {
        FUN_000ffb3c(PaneOf(&nowDigits[i]), 1);
        FUN_000ffb3c(PaneOf(&bestDigits[i]), 1);
    }
    FUN_000ffb3c(PaneOf(nowUnit), 1);
    FUN_000ffb3c(PaneOf(bestUnit), 1);
    FUN_000ffb3c(PaneOf(bestNone), 1);
    if (hasPlate && !newBest)
        (*plate)->SetHidden(0);
    if (showScore) {
        SetFrame(title, 2);
        SetFrame(bestTitle, 3);
        u32 color = 0x80808080;
        if (markNow)
            color = FUN_00218bf4();
        FUN_001e4b20(DAT_002ec1b0, now);
        ShowNumber(nowDigits, now, color);
        FUN_000ffb3c(PaneOf(nowUnit), 0);
        if (!noBest) {
            u32 color = 0x80808080;
            if (markBest)
                color = FUN_00218bf4();
            FUN_001e4b20(DAT_002ec1b8, best);
            ShowNumber(bestDigits, best, color);
            FUN_000ffb3c(PaneOf(bestUnit), 0);
        } else {
            FUN_000ffb3c(PaneOf(bestNone), 0);
        }
        if (newBest) {
            FUN_000ffb3c(PaneOf(unit), 0);
            SetFrame(unit, 0);
            (*notice)->SetHidden(0);
        }
    } else {
        if (allowNotice && showNotice && !hasPlate) {
            FUN_000ffb3c(PaneOf(noticeText), 0);
            (*notice)->SetHidden(0);
        }
        SetFrame(title, 0);
        SetFrame(bestTitle, 1);
        FUN_000ffb3c(PaneOf(nowIconItem), 0);
        SetFrame(nowIconItem, nowIcon);
        if (!noBest) {
            FUN_000ffb3c(PaneOf(bestIconItem), 0);
            SetFrame(bestIconItem, bestIcon);
        } else {
            FUN_000ffb3c(PaneOf(bestNone), 0);
        }
        if (newBest) {
            FUN_000ffb3c(PaneOf(unit), 0);
            SetFrame(unit, 1);
            (*notice)->SetHidden(0);
        }
    }
}
