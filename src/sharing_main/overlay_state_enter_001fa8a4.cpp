/* HSTMATCH module=hstp_trans_main.prx start=0x001fa8a4 end=0x001fad68 symbol=FUN_001fa8a4 lang=c++ rodata=0x002d91a8 */
/* Reconstruction by an AI agent: port of overlay_state_enter_001ec564.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/overlay_parts.h"

#pragma inline_depth(8)

struct DialogEntry {
    char pad00[0xe];
    unsigned short flags;               /* 0x0e */
};

struct DialogPages {
    char pad00[0x10];
    DialogEntry **data;                 /* 0x10 */
    int count;                     /* 0x14 */
};

struct Dialog {
    char pad00[0x54];
    DialogPages *pages;                 /* 0x54 */
};

struct PartHolder;

extern "C" {
extern const char DAT_002d0050[];       /* "sprite.h" */
extern const char DAT_002d005c[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0090[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
void FUN_001f6e3c(const char *, ...);
extern int DAT_003daec4;
extern int DAT_003e1e04;
extern int DAT_003e1e30;
extern MatchRules *DAT_003e1e84;
extern int DAT_003e1f60;
extern Dialog *DAT_003ea8ec;
extern int DAT_003f39a8;
void FUN_000647e0(float value, int ramp, int frames);
void FUN_000be4b4(int);
void FUN_000c8b84(int);
PartHolder *FUN_00100f4c(int);
void FUN_00108558(OverlayMark *);
void FUN_00108dac(OverlayMarks *);
void FUN_00108f54(Dialog *, int);
void FUN_0011e940(Dialog *, int kind, const char *text, int, int);
void FUN_001f8d74(OverlayMarksRef *);
void FUN_001f9f68(OverlayPartA *, bool visible, int mode);
void FUN_001fadcc(OverlayObj *);
void FUN_0020acd0(PartHolder *, int);
void FUN_0020ad2c(PartHolder *, int);
const char *FUN_0020d1e0(int bank, int group, int index);
}

static inline DialogEntry *FirstSprite(DialogPages *pages)
{
    if (!(pages->count > 0)) {
        FUN_001f6e3c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {
        }
    }
    return pages->data[0];
}

static inline bool Eq(int a, int b) { return a == b; }

/* Same body as FUN_001f8ca4 after its store. */
static inline void PlaceMarks(OverlayMarks *p)
{
    for (unsigned i = 0; i < OVERLAY_MARKS; i++) {
        p->mark[i]->x = (float)p->x;
        p->mark[i]->y = (float)p->y;
        if (i == 2 && (DAT_003e1e84->doubles != 0) ^ 1)
            p->mark[i]->y = p->mark[i]->y - 14.0f;
        FUN_00108558(p->mark[i]);
    }
    FUN_00108dac(p);
}

static inline void SetMarksX(OverlayMarksRef *h, int x)
{
    bool changed = h->p->x != x;
    h->p->x = x;
    if (changed)
        PlaceMarks(h->p);
}

static inline void SetMarksY(OverlayMarksRef *h, int y)
{
    bool changed = h->p->y != y;
    h->p->y = y;
    if (changed)
        PlaceMarks(h->p);
}

/* Leaves the current state (states 5 and 8 close the message box once it is idle; 6, 7, 9 and 10 can only be left for
   each other) and enters the new one. */
extern "C" void FUN_001fa8a4(OverlayObj *self, int state, int again)
{
    switch (self->unk0c) {
    case 5:
    case 8: {
        Dialog *dialog = DAT_003ea8ec;
        if ((FirstSprite(dialog->pages)->flags & 3) == 0) {
            FUN_00108f54(dialog, 1);
            FUN_001fadcc(self);
        }
        break;
    }
    case 6:
    case 7:
    case 9:
    case 10:
        if (state != 6 && state != 7 && state != 9 && state != 10)
            return;
        break;
    }
    self->unk0c = state;
    switch (state) {
    case 0:
    case 1: {
        self->unk1c = state == 1;
        if (again == 0) {
            self->unk10 = 0;
            self->unk1e = 0;
        }
        FUN_001f9f68(self->part_a, self->unk10 == 2 || self->unk1c != 0, self->unk10);
        self->part_a->count = self->unk14;
        self->part_a->Show();
        self->part_b->Show();
        self->unk1d = Eq(self->unk0c, 0);
        SetMarksX((OverlayMarksRef *)self->link, 0);
        SetMarksY((OverlayMarksRef *)self->link, -26);
        ((OverlayMarksRef *)self->link)->p->Show();
        break;
    }
    case 3:
        FUN_0020ad2c(FUN_00100f4c(DAT_003e1f60), 0);
        break;
    case 4:
        FUN_0020acd0(FUN_00100f4c(DAT_003e1f60), 0);
        break;
    case 5:
    case 8:
        switch (DAT_003f39a8) {
        case 42:
        case 49:
            FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(17, 7, 0), 0, 0);
            break;
        case 68:
            FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(17, 16, 2), 0, 0);
            break;
        default:
            FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(17, 7, 1), 0, 0);
            break;
        }
        FUN_001f8d74((OverlayMarksRef *)self->link);
        break;
    case 9:
        if (DAT_003e1e04 != 0)
            FUN_000be4b4(DAT_003e1e04);
        if (DAT_003e1e30 != 0)
            FUN_000c8b84(DAT_003e1e30);
        FUN_0011e940(DAT_003ea8ec, 0, FUN_0020d1e0(17, 16, 8), 0, 0);
        self->unk18 = 30;
        break;
    case 6:
    case 10:
        FUN_000647e0(65535.0f, DAT_003daec4, 15);
        break;
    case 2:
    case 7:
        break;
    }
}
