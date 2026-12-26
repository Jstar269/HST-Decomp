/* HSTMATCH module=EBOOT.BIN start=0x00173e84 end=0x00174040 symbol=FUN_00173e84 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define VALUE_UNSET 0x7fffffff
#define ROWS_SHOWN 4

struct IdList {
    int *ids;
    int count;
};

struct SlotManager {
    int unk00;
    int kind;      /* 0x04 */
};

/* Item shown in the slots: five option ids (unset here) and the item id. */
struct ItemChoice {
    int option[5];
    int id;
};

struct ItemMenu {
    char pad000[0x174];
    void *view;            /* 0x174 */
    SlotManager *slots;    /* 0x178 */
    char pad17c[0x1d4 - 0x17c];
    IdList *items;         /* 0x1d4 */
    char pad1d8[0x548 - 0x1d8];
    int (*item_id)(int);   /* 0x548 */
    char pad54c[0x560 - 0x54c];
    int cursor;            /* 0x560 */
    int selected;          /* 0x564 */
    int top;               /* 0x568 */
};

extern "C" {
extern int DAT_002e05fc; /* 0 */
extern int DAT_002e0600; /* 0 */
extern int DAT_002c1f38[][4];
void FUN_0017d59c(SlotManager *, ItemChoice *, int, int, int, int);
void FUN_00184040(void *view, int item, int, int, int, int);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Moves the cursor by `step`, scrolls the list to keep it visible and shows item `item` in every slot. */
extern "C" void FUN_00173e84(ItemMenu *self, int step, int item, int arg3, int arg4)
{
    int last_top = self->items->count < ROWS_SHOWN ? 0 : self->items->count - ROWS_SHOWN;
    if (step < 0) {
        if (self->cursor + step < 0) {
            self->cursor = 0;
            self->top = self->selected;
            self->top = Clamp(self->top, DAT_002e05fc, last_top);
        } else {
            self->cursor += step;
        }
    } else {
        if (self->cursor + step > ROWS_SHOWN - 1) {
            self->cursor = ROWS_SHOWN - 1;
            self->top = self->selected - (ROWS_SHOWN - 1);
            self->top = Clamp(self->top, DAT_002e0600, last_top);
        } else {
            self->cursor += step;
        }
    }
    ItemChoice choice;
    choice.id = self->item_id(item);
    choice.option[0] = VALUE_UNSET;
    choice.option[1] = VALUE_UNSET;
    choice.option[2] = VALUE_UNSET;
    choice.option[3] = VALUE_UNSET;
    choice.option[4] = VALUE_UNSET;
    for (int i = 0; i < 4; i++) {
        FUN_0017d59c(self->slots, &choice, 0, 1, DAT_002c1f38[self->slots->kind][i], 1);
    }
    FUN_00184040(self->view, item, 0, 1, arg3, arg4);
}
