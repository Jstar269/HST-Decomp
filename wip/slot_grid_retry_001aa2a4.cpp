/* HSTMATCH module=EBOOT.BIN start=0x001aa2a4 end=0x001aa450 symbol=FUN_001aa2a4 lang=c++ */
struct Widget {
    virtual void unk0();
    virtual void setVisible(int);
    char unk04[0xf8 - 4];
    int text;
    char unkfc[0x138 - 0xfc];
    int active;
};
struct Entry {
    int unk0;
    Widget *widget;
    int unk8;
};
struct Item {
    void *widget;
    int unk04[4];
};
struct Menu {
    char unk00[0xd4];
    Item items[2];
    char unkfc[0x3cc - 0xfc];
    Entry entries[2];
};
struct Row {
    int *values;
    int unk04;
    int unk08;
};
struct Rows {
    Row *data;
    int size;
    int capacity;
    int value(int row, int column) const {
        return data[row].values[column];
    }
};
struct Context {
    char unk00[0x330];
    Rows flags;
    char unk33c[0x390 - 0x33c];
    Rows ids;
};
extern "C" Context *FUN_0019d474();
extern "C" void FUN_000ffb3c(void *, int);
extern "C" void FUN_0010d4a8(Widget *);
extern "C" int FUN_001fecb4(int);

static inline int updateRow(Menu *self, const Rows *ids, const Rows *flags, int row, int count)
{
    for (int column = 0; column < 3; ++column) {
        if (flags->value(row, column) != 0) {
            int id = ids->value(row, column);
            Entry *entry = &self->entries[count];
            Item *item = &self->items[count];
            entry->widget->setVisible(0);
            int text = FUN_001fecb4(id);
            Widget *widget = entry->widget;
            widget->text = text;
            widget->active = 1;
            FUN_0010d4a8(widget);
            FUN_000ffb3c(item->widget, 0);
            if (++count >= 2)
                break;
        }
    }
    return count;
}
extern "C" void FUN_001aa2a4(Menu *self)
{
    Rows *ids = &FUN_0019d474()->ids;
    Rows *flags = &FUN_0019d474()->flags;
    for (int i = 0; i < 2; ++i) {
        self->entries[i].widget->setVisible(1);
        FUN_000ffb3c(self->items[i].widget, 1);
    }
    int count = 0;
    for (int row = 0; row < 2; ++row) {
        count = updateRow(self, ids, flags, row, count);
        if (count >= 2)
            return;
    }
}
// NEAR 60/107: retail recomputes both row and column offsets, retains the
// menu in s8, and computes the item address before the virtual call. This
// inline row helper gets the same length but retains different induction
// variables, register colouring and address schedule. Types are provisional.
// A flat typed loop, unsigned row and column counters, disabling loop
// invariants, and passing entry/item cursors by reference did not improve it.
// Prior draft also ruled out disabling strength reduction and index casts.
// near miss from lane terraflex-20261205 (unreviewed)
