/* HSTMATCH module=EBOOT.BIN start=0x0023d714 end=0x0023dab8 symbol=FUN_0023d714 lang=c++ */
#pragma opt_strength_reduction off
struct Widget {
    char unk00[0x24];
    int value;
    int value2;
};
struct Row {
    Widget *widget;
    int base;
    char unk08[12];
};
struct Owner {
    char unk00[0x6bc];
    Widget *root;
    char unk6c0[0x10];
    Row main[20];
    Row other[10];
};
struct Info { int unk00; float value; };
extern "C" {
extern int DAT_0034a77c;
void *FUN_00238d58();
int FUN_0023a80c(void *);
void FUN_000ffb3c(Widget *, int);
Info *FUN_0016b21c(int);
int FUN_0024dd40(float, int);
}
static inline void SetValue(Widget *widget, int value)
{
    widget->value = value;
    widget->value2 = value;
}
extern "C" void FUN_0023d714(Owner *self)
{
    int mode = FUN_0023a80c(FUN_00238d58());
    int largest = 0;
    for (int i = 0; i < 10; ++i)
        FUN_000ffb3c(self->main[i + 10].widget, 1);
    for (int i = 0; i < 15; ++i) {
        int value = FUN_0024dd40(FUN_0016b21c(i)->value, DAT_0034a77c);
        if (value > largest)
            largest = value;
    }
    if (largest >= 2)
        FUN_000ffb3c(self->root, 0);
    else
        FUN_000ffb3c(self->root, 1);
    if (largest >= 6) {
        for (int i = 0; i < 10; ++i) {
            Row *a = &self->main[i];
            Row *b = &self->other[i];
            if (i < largest) {
                FUN_000ffb3c(a->widget, 0);
                if (i == 7 || i == 6 || i == 4 || i == 2 || i == 1) {
                    if (mode != 0)
                        SetValue(a->widget, a->base + i + 12);
                    else
                        SetValue(a->widget, a->base + i);
                } else {
                    SetValue(a->widget, a->base + i);
                }
                FUN_000ffb3c(b->widget, 0);
                if (i % 2 == 0)
                    SetValue(b->widget, b->base);
                else
                    SetValue(b->widget, b->base + 1);
            } else {
                FUN_000ffb3c(a->widget, 1);
                FUN_000ffb3c(b->widget, 1);
            }
        }
    } else {
        for (int i = 0; i < 10; ++i) {
            Row *a = &self->main[i];
            Row *b = &self->other[i];
            if (i < largest) {
                FUN_000ffb3c(a->widget, 0);
                if (i == 7 || i == 6 || i == 4 || i == 2 || i == 1) {
                    if (mode != 0)
                        SetValue(a->widget, a->base + i + 12);
                    else
                        SetValue(a->widget, a->base + i);
                } else {
                    SetValue(a->widget, a->base + i);
                }
                FUN_000ffb3c(b->widget, 0);
            } else {
                FUN_000ffb3c(a->widget, 1);
                FUN_000ffb3c(b->widget, 1);
            }
            switch (i) {
            case 0: case 2: case 4: case 5: case 7: case 9:
                SetValue(b->widget, b->base);
                break;
            default:
                SetValue(b->widget, b->base + 1);
                break;
            }
        }
    }
}
// NEAR 219/233. The starter draft used pointer addresses where the retail
// code loads the row's base word; this version uses typed 20-byte rows and
// preserves that value. Register allocation, the two loop bodies and switch
// branches remain different. Direct OR tests, switch cases, unsigned index,
// and float/int call order did not close the gap. The strength-reduction
// pragma and shared row/widget types remain provisional.
// near miss from lane terraflex-20261205 (unreviewed)
