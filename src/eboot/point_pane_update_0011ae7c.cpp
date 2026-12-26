/* HSTMATCH module=EBOOT.BIN start=0x0011ae7c end=0x0011b3d0 symbol=FUN_0011ae7c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Draws the point pane: for both sides the sign or bonus layer that belongs to the queued entry, the point text and the digits of its value, then updates the pane. */
#include "hst/tick_obj.h"
#include "hst/inp_panes.h"

#define DEBUG_FLAG_ENABLE 0x800
#define POINT_SIDE_COUNT 2
#define POINT_ITEMS_PER_SIDE 5
#define POINT_DIGIT_COUNT 4
#define POINT_ITEM_COUNT 35
#define MODE_WITH_OFFSET 7
#define ENTRY(self, n) ((&(self)->cur)[n])     /* cur, then next */

struct PointLayer {
    virtual void s0();
    virtual void Show(bool shown);
    char pad04[0x60 - 4];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
    char pad68[0x78 - 0x68];
    float alpha;            /* 0x78 */
};

struct PointPaneBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void Update();
};

struct PointPane {
    PointPaneBase *pane;    /* 0x00 */
    PointLayer *minus[POINT_SIDE_COUNT];    /* 0x04 */
    PointLayer *plus[POINT_SIDE_COUNT];     /* 0x0c */
    PointLayer *bonusC;     /* 0x14 */
    PointLayer *bonusB;     /* 0x18 */
    PointLayer *bonusA;     /* 0x1c */
    PaneItem *item[POINT_ITEM_COUNT];       /* 0x20 */
};

struct PointPaneOwner {
    char pad00[0x3c];
    PointPane *points;      /* 0x3c */
};

struct GameMode {
    char pad00[0x3c];
    int mode;               /* 0x3c */
};

extern "C" {
extern unsigned DAT_002d5ab0;
extern void *DAT_00338c20;
extern GameMode *DAT_003386b0;
extern PaneItemDef DAT_002d9ef8[POINT_ITEM_COUNT];
int FUN_000fb7b8(void *);
int FUN_0000d530(int);
void FUN_000ffb3c(PaneItem *, bool);
void FUN_00103480(PointPaneBase *);
}

inline void SetFrame(PaneItem *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

extern "C" void FUN_0011ae7c(TickObj *self)
{
    if (!(DAT_002d5ab0 & DEBUG_FLAG_ENABLE))
        return;
    if (DAT_00338c20 && FUN_000fb7b8(DAT_00338c20))
        return;
    if (self->unkc8)
        return;
    PointPane *points = ((PointPaneOwner *)self->owner)->points;
    PointPaneBase *pane = points->pane;
    for (int i = 0; i < POINT_SIDE_COUNT; i++) {
        int value = ENTRY(self, i).unk4;
        PointLayer *layer = points->minus[i];
        PointLayer *plus = points->plus[i];
        PointLayer *bonusB = points->bonusB;
        PointLayer *bonusA = points->bonusA;
        PointLayer *bonusC = points->bonusC;
        int text = 0;
        int digit = 1;
        int color;
        int first = 0;
        color = 0;
        bool bonus = false;
        layer->Show(true);
        plus->Show(true);
        if (i == 0) {
            bonusB->Show(true);
            bonusA->Show(true);
            bonusC->Show(true);
        }
        if (value != 0) {
            if (ENTRY(self, i).kind == 8) {
                if (i != 0)
                    continue;
                bonusA->Show(false);
                layer = bonusA;
                text = 30;
                digit = text;
                first = 2;
                bonus = true;
            } else if (ENTRY(self, i).kind == 9) {
                if (i != 0)
                    continue;
                bonusB->Show(false);
                layer = bonusB;
                text = 25;
                digit = text;
                first = 2;
                bonus = true;
            } else if (ENTRY(self, i).kind == 10) {
                if (i != 0)
                    continue;
                bonusC->Show(false);
                layer = bonusC;
                text = 20;
                digit = text;
                first = 2;
                bonus = true;
            } else {
                layer->Show(value < 0);
                plus->Show(value > 0);
                if (value < 0) {
                    layer = plus;
                    text = 10;
                    digit = 11;
                }
            }
        }
        int index = text + i * POINT_ITEMS_PER_SIDE;
        PaneItem *place = points->item[index];
        if (value > 0) {
            switch (ENTRY(self, i).kind) {
            case 4: color = 3; break;
            case 5: color = 1; break;
            case 6: color = 2; break;
            default: color = 0; break;
            }
        } else if (value < 0) {
            switch (ENTRY(self, i).kind) {
            case 4: color = 1; break;
            case 5: color = 2; break;
            case 6: color = 3; break;
            default: color = 0; break;
            }
        }
        SetFrame(place, color + DAT_002d9ef8[index].value);
        for (int j = first; j < POINT_DIGIT_COUNT; j++) {
            place = points->item[digit + i * POINT_ITEMS_PER_SIDE + j];
            switch (j) {
            case 0:
                color = value >= 0 ? 10 : 11;
                break;
            case 1:
                FUN_000ffb3c(place, FUN_0000d530(value) < 100);
                color = FUN_0000d530(value) / 100 % 10;
                break;
            case 2:
                FUN_000ffb3c(place, FUN_0000d530(value) < 10);
                color = FUN_0000d530(value) / 10 % 10;
                break;
            case 3:
                FUN_000ffb3c(place, FUN_0000d530(value) < 1);
                color = FUN_0000d530(value) % 10;
                break;
            }
            SetFrame(place, color + DAT_002d9ef8[digit + i * POINT_ITEMS_PER_SIDE + j].value);
        }
        if (bonus) {
            layer->x = 0.0f;
            if (DAT_003386b0->mode == MODE_WITH_OFFSET)
                layer->y = -24.0f;
            else
                layer->y = 0.0f;
        } else {
            layer->y = ENTRY(self, i).value;
        }
        layer->alpha = 1.0f;
    }
    FUN_00103480(pane);
    pane->Update();
}
