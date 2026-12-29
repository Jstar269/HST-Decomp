/* HSTMATCH module=EBOOT.BIN start=0x001ac970 end=0x001acb5c symbol=FUN_001ac970 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the slots of the grid are one array, the back ones six after the front ones, instead of two panes and a byte offset; exact match verified; names and types await human review. */

#define COLOR_LOCKED 0x80808080
#define KIND_EMPTY 6
#define KIND_ICONS 5
#define FIRST_ICON 7
#define LAST_ICON 12
#define BACK_SLOTS 6        /* the grid has six entries */

struct IntVec {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};

/* State owner returned by FUN_0019d474(). */
struct MenuData {
    char pad000[0x360];
    IntVec kinds;           /* 0x360 */
    IntVec locked;          /* 0x36c */
};

struct Widget {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void SetImage(int image);
};

struct Slot {
    unsigned *color;
    int unk04[3];
    unsigned normal;        /* 0x10 */
};

struct Icon {
    int unk00;
    Widget *widget;         /* 0x04 */
    int unk08;
};

struct GridMenu {
    void *list;             /* 0x000 */
    char pad004[0x24 - 4];
    Slot slots[2 * BACK_SLOTS]; /* 0x024 the entries of the grid, then what lies behind each */
    char pad114[0x86c - 0x114];
    Icon icons[14];         /* 0x86c */
    void *cursor;           /* 0x914 */
    int imageOn;            /* 0x918 */
    int imageOff;           /* 0x91c */
};

extern "C" {
void FUN_000ffb3c(void *node, int on);
void FUN_00103628(void *list, int on);
void FUN_0010b6d4(void *cursor, int first, int last);
MenuData *FUN_0019d474(void);
void FUN_001acb5c(GridMenu *self, int redirect);
void FUN_001acc30(GridMenu *self, int unused);
void FUN_001acf64(GridMenu *self, int unused);
void FUN_001ad350(GridMenu *self, int unused);
void FUN_001ad604(GridMenu *self, int unused);
void FUN_001ad89c(GridMenu *self, int unused);
}

/* Shows every entry of the grid as open or locked and refreshes the panes. */
extern "C" void FUN_001ac970(GridMenu *self)
{
    FUN_0010b6d4(self->cursor, 0, 5);
    FUN_00103628(self->list, 0);
    IntVec &locked = FUN_0019d474()->locked;
    IntVec &kinds = FUN_0019d474()->kinds;
    for (int i = 0; i < locked.size; i++) {
        if (kinds[i] != KIND_EMPTY) {
            Slot *back = &self->slots[i + BACK_SLOTS];
            Slot *slot = &self->slots[i];
            if (locked[i] != 0) {
                FUN_000ffb3c(back->color, 1);
                *slot->color = COLOR_LOCKED;
            } else {
                FUN_000ffb3c(back->color, 0);
                *slot->color = slot->normal;
            }
            if (kinds[i] == KIND_ICONS) {
                for (int k = FIRST_ICON; k <= LAST_ICON; k++) {
                    Icon *icon = &self->icons[k];
                    if (locked[i] != 0) {
                        icon->widget->SetImage(self->imageOn);
                    } else {
                        icon->widget->SetImage(self->imageOff);
                    }
                }
            }
        }
    }
    FUN_001acb5c(self, 1);
    FUN_001acc30(self, 0);
    FUN_001acf64(self, 0);
    FUN_001ad350(self, 0);
    FUN_001ad604(self, 0);
    FUN_001ad89c(self, 0);
}
