/* HSTMATCH module=EBOOT.BIN start=0x001ec564 end=0x001ec9f8 symbol=FUN_001ec564 lang=c++ rodata=0x002c8d68 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_00331b84;
extern int DAT_00338ac4;
extern int DAT_00338af0;
extern MatchRules *DAT_00338b44;
extern int DAT_00338c20;
extern Dialog *DAT_003415ac;
extern int DAT_0034a678;
void FUN_0006391c(float value, int ramp, int frames);
void FUN_000bb06c(int);
void FUN_000c5100(int);
PartHolder *FUN_000fb810(int);
void FUN_00102c54(OverlayMark *);
void FUN_00103480(OverlayMarks *);
void FUN_00103628(Dialog *, int);
void FUN_00114168(Dialog *, int kind, const char *text, int, int);
void FUN_001eaad0(OverlayMarksRef *);
void FUN_001ebc5c(OverlayPartA *, bool visible, int mode);
void FUN_001eca5c(OverlayObj *);
void FUN_001fc5b8(PartHolder *, int);
void FUN_001fc614(PartHolder *, int);
const char *FUN_001fea10(int bank, int group, int index);
}

static inline bool Eq(int a, int b) { return a == b; }

/* Same body as FUN_001ea930 and FUN_001eaa00 after their stores. */
static inline void PlaceMarks(OverlayMarks *p)
{
    for (unsigned i = 0; i < OVERLAY_MARKS; i++) {
        p->mark[i]->x = (float)p->x;
        p->mark[i]->y = (float)p->y;
        if (i == 2 && (DAT_00338b44->doubles != 0) ^ 1)
            p->mark[i]->y = p->mark[i]->y - 14.0f;
        FUN_00102c54(p->mark[i]);
    }
    FUN_00103480(p);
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
extern "C" void FUN_001ec564(OverlayObj *self, int state, int again)
{
    switch (self->unk0c) {
    case 5:
    case 8: {
        Dialog *dialog = DAT_003415ac;
        if ((dialog->pages->data[0]->flags & 3) == 0) {
            FUN_00103628(dialog, 1);
            FUN_001eca5c(self);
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
        FUN_001ebc5c(self->part_a, self->unk10 == 2 || self->unk1c != 0, self->unk10);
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
        FUN_001fc614(FUN_000fb810(DAT_00338c20), 0);
        break;
    case 4:
        FUN_001fc5b8(FUN_000fb810(DAT_00338c20), 0);
        break;
    case 5:
    case 8:
        switch (DAT_0034a678) {
        case 42:
        case 49:
            FUN_00114168(DAT_003415ac, 1, FUN_001fea10(17, 7, 0), 0, 0);
            break;
        case 68:
            FUN_00114168(DAT_003415ac, 1, FUN_001fea10(17, 16, 2), 0, 0);
            break;
        default:
            FUN_00114168(DAT_003415ac, 1, FUN_001fea10(17, 7, 1), 0, 0);
            break;
        }
        FUN_001eaad0((OverlayMarksRef *)self->link);
        break;
    case 9:
        if (DAT_00338ac4 != 0)
            FUN_000bb06c(DAT_00338ac4);
        if (DAT_00338af0 != 0)
            FUN_000c5100(DAT_00338af0);
        FUN_00114168(DAT_003415ac, 0, FUN_001fea10(17, 16, 8), 0, 0);
        self->unk18 = 30;
        break;
    case 6:
    case 10:
        FUN_0006391c(65535.0f, DAT_00331b84, 15);
        break;
    case 2:
    case 7:
        break;
    }
}
