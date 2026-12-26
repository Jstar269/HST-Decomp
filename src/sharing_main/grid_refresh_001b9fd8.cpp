/* HSTMATCH module=hstp_trans_main.prx start=0x001b9fd8 end=0x001ba1c4 symbol=FUN_001b9fd8 lang=c++ */
/* Clone of src/eboot/grid_refresh_001ac970.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); MATCH-PENDING matching idiom: the back pane is reached through a separate byte offset (BackPane).; exact match verified; names and types await human review. */

#define COLOR_LOCKED 0x80808080
#define KIND_EMPTY 6
#define KIND_ICONS 5
#define FIRST_ICON 7
#define LAST_ICON 12

struct IntVec {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};

/* State owner returned by FUN_001aa91c(). */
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

struct Pane {
    void *unk00;
    char pad04[0x24 - 4];
    Slot slots[4];          /* 0x24 */
    int unk74;
};

struct Icon {
    int unk00;
    Widget *widget;         /* 0x04 */
    int unk08;
};

struct GridMenu {
    Pane panes[2];          /* 0x000 */
    char pad0f0[0x86c - 0xf0];
    Icon icons[14];         /* 0x86c */
    void *cursor;           /* 0x914 */
    int imageOn;            /* 0x918 */
    int imageOff;           /* 0x91c */
};

extern "C" {
void FUN_00105470(void *node, int on);
void FUN_00108f54(void *list, int on);
void FUN_001118ac(void *cursor, int first, int last);
MenuData *FUN_001aa91c(void);
void FUN_001ba1c4(GridMenu *self, int redirect);
void FUN_001ba298(GridMenu *self, int unused);
void FUN_001ba5cc(GridMenu *self, int unused);
void FUN_001ba9b8(GridMenu *self, int unused);
void FUN_001bac6c(GridMenu *self, int unused);
void FUN_001baf04(GridMenu *self, int unused);
}

/* Back pane seen from the slot at `offset`: its slots[0] is that slot. */
static inline Pane *BackPane(GridMenu *self, unsigned offset) { return (Pane *)((unsigned)self + (offset + (int)sizeof(Pane))); }
/* Shows every entry of the grid as open or locked and refreshes the panes. */
extern "C" void FUN_001b9fd8(GridMenu *self)
{
    FUN_001118ac(self->cursor, 0, 5);
    FUN_00108f54(self->panes[0].unk00, 0);
    IntVec &locked = FUN_001aa91c()->locked;
    IntVec &kinds = FUN_001aa91c()->kinds;
    for (int i = 0; i < locked.size; i++) {
        if (kinds[i] != KIND_EMPTY) {
            Slot *back = BackPane(self, i * (int)sizeof(Slot))->slots;
            Slot *slot = &self->panes[0].slots[i];
            if (locked[i] != 0) {
                FUN_00105470(back->color, 1);
                *slot->color = COLOR_LOCKED;
            } else {
                FUN_00105470(back->color, 0);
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
    FUN_001ba1c4(self, 1);
    FUN_001ba298(self, 0);
    FUN_001ba5cc(self, 0);
    FUN_001ba9b8(self, 0);
    FUN_001bac6c(self, 0);
    FUN_001baf04(self, 0);
}
