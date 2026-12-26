/* HSTMATCH module=hstp_trans_main.prx start=0x00126050 end=0x001265a4 symbol=FUN_00126050 lang=c++ */
/* Reconstruction by an AI agent: port of point_pane_update_0011ae7c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern unsigned DAT_0037c440;
extern void *DAT_003e1f60;
extern GameMode *DAT_003e19f0;
extern PaneItemDef DAT_00380ed8[POINT_ITEM_COUNT];
int FUN_00100ef4(void *);
int FUN_0000d548(int);
void FUN_00105470(PaneItem *, bool);
void FUN_00108dac(PointPaneBase *);
}

inline void SetFrame(PaneItem *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

extern "C" void FUN_00126050(TickObj *self)
{
    if (!(DAT_0037c440 & DEBUG_FLAG_ENABLE))
        return;
    if (DAT_003e1f60 && FUN_00100ef4(DAT_003e1f60))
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
        SetFrame(place, color + DAT_00380ed8[index].value);
        for (int j = first; j < POINT_DIGIT_COUNT; j++) {
            place = points->item[digit + i * POINT_ITEMS_PER_SIDE + j];
            switch (j) {
            case 0:
                color = value >= 0 ? 10 : 11;
                break;
            case 1:
                FUN_00105470(place, FUN_0000d548(value) < 100);
                color = FUN_0000d548(value) / 100 % 10;
                break;
            case 2:
                FUN_00105470(place, FUN_0000d548(value) < 10);
                color = FUN_0000d548(value) / 10 % 10;
                break;
            case 3:
                FUN_00105470(place, FUN_0000d548(value) < 1);
                color = FUN_0000d548(value) % 10;
                break;
            }
            SetFrame(place, color + DAT_00380ed8[digit + i * POINT_ITEMS_PER_SIDE + j].value);
        }
        if (bonus) {
            layer->x = 0.0f;
            if (DAT_003e19f0->mode == MODE_WITH_OFFSET)
                layer->y = -24.0f;
            else
                layer->y = 0.0f;
        } else {
            layer->y = ENTRY(self, i).value;
        }
        layer->alpha = 1.0f;
    }
    FUN_00108dac(pane);
    pane->Update();
}
