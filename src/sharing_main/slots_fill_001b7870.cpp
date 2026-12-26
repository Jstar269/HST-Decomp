/* HSTMATCH module=hstp_trans_main.prx start=0x001b7870 end=0x001b7a1c symbol=FUN_001b7870 lang=c++ */
/* Clone of src/eboot/slots_fill_001aa2a4.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); MATCH-PENDING matching idiom: the marks pane is reached through a separate byte offset (MarkPane).; exact match verified; names and types await human review. */

#define SLOT_COUNT 2
#define ROW_COUNT 2
#define COLUMN_COUNT 3

struct IntVec {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};

struct IntVecVec {
    IntVec *data;
    unsigned size;
    unsigned capacity;
    IntVec &operator[](unsigned i) { return data[i]; }
};

/* State owner returned by FUN_001aa91c(). */
struct MenuData {
    char pad000[0x330];
    IntVecVec chosen;       /* 0x330 */
    char pad33c[0x390 - 0x33c];
    IntVecVec texts;        /* 0x390 */
};

struct Label {
    virtual void v0();
    virtual void Hide(int hidden);
    char pad004[0xf8 - 4];
    const char *text;       /* 0x0f8 */
    char pad0fc[0x138 - 0xfc];
    int dirty;              /* 0x138 */
};

struct LabelSlot {
    int unk00;
    Label *label;           /* 0x04 */
    int unk08;
};

struct Slot {
    void *node;
    int unk04[4];
};

struct Pane {
    char pad00[0x20];
    Slot slots[2];          /* 0x20 */
};

struct MenuScreen {
    char pad000[0xb4];
    Pane marks;             /* 0x0b4 */
    char pad0fc[0x3cc - 0xfc];
    LabelSlot labels[2];    /* 0x3cc */
};

extern "C" {
MenuData *FUN_001aa91c(void);
void FUN_00105470(void *node, int on);
void FUN_00113a50(Label *label);
const char *FUN_0020d484(int index);
}

/* Pane of the marks seen from the slot at `offset`: its slots[0] is that slot. */
static inline Pane *MarkPane(MenuScreen *self, unsigned offset)
{
    return (Pane *)((unsigned)self + (offset + 0xb4));
}

static inline void SetHidden(Slot *slot, bool hidden)
{
    if (hidden) {
        FUN_00105470(slot->node, 1);
    } else {
        FUN_00105470(slot->node, 0);
    }
}

/* Hides the two slots, then fills them with the texts of the first two chosen cells. */
extern "C" void FUN_001b7870(MenuScreen *self)
{
    IntVecVec &texts = FUN_001aa91c()->texts;
    IntVecVec &chosen = FUN_001aa91c()->chosen;
    for (int i = 0; i < SLOT_COUNT; i++) {
        self->labels[i].label->Hide(1);
        FUN_00105470(self->marks.slots[i].node, 1);
    }
    int count = 0;
    for (int row = 0; row < ROW_COUNT; row++) {
        for (int column = 0; column < COLUMN_COUNT; column++) {
            if (chosen[row][column] != 0) {
                int text = texts[row][column];
                LabelSlot *slot = &self->labels[count];
                Slot *mark = MarkPane(self, count * (int)sizeof(Slot))->slots;
                bool hidden = false;
                slot->label->Hide(hidden);
                const char *string = FUN_0020d484(text);
                Label *label = slot->label;
                label->text = string;
                label->dirty = 1;
                FUN_00113a50(label);
                SetHidden(mark, hidden);
                count++;
                if (count >= SLOT_COUNT) {
                    break;
                }
            }
        }
        if (count >= SLOT_COUNT) {
            break;
        }
    }
}
