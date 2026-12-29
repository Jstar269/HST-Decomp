/* HSTMATCH module=EBOOT.BIN start=0x001aa2a4 end=0x001aa450 symbol=FUN_001aa2a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the slots of the screen are one array with the marks nine from its start, instead of a pane reached by a byte offset; exact match verified; names and types await human review. */

#define SLOT_COUNT 2
#define ROW_COUNT 2
#define COLUMN_COUNT 3
#define FIRST_MARK 9        /* the slots of the two marks follow nine others */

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

/* State owner returned by FUN_0019d474(). */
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

struct MenuScreen {
    char pad000[0x20];
    Slot slots[FIRST_MARK + SLOT_COUNT]; /* 0x020 */
    char pad0fc[0x3cc - 0xfc];
    LabelSlot labels[2];    /* 0x3cc */
};

extern "C" {
MenuData *FUN_0019d474(void);
void FUN_000ffb3c(void *node, int on);
void FUN_0010d4a8(Label *label);
const char *FUN_001fecb4(int index);
}

static inline void SetHidden(Slot *slot, bool hidden)
{
    if (hidden) {
        FUN_000ffb3c(slot->node, 1);
    } else {
        FUN_000ffb3c(slot->node, 0);
    }
}

/* Hides the two slots, then fills them with the texts of the first two chosen cells. */
extern "C" void FUN_001aa2a4(MenuScreen *self)
{
    IntVecVec &texts = FUN_0019d474()->texts;
    IntVecVec &chosen = FUN_0019d474()->chosen;
    for (int i = 0; i < SLOT_COUNT; i++) {
        self->labels[i].label->Hide(1);
        FUN_000ffb3c(self->slots[i + FIRST_MARK].node, 1);
    }
    int count = 0;
    for (int row = 0; row < ROW_COUNT; row++) {
        for (int column = 0; column < COLUMN_COUNT; column++) {
            if (chosen[row][column] != 0) {
                int text = texts[row][column];
                LabelSlot *slot = &self->labels[count];
                Slot *mark = &self->slots[count + FIRST_MARK];
                bool hidden = false;
                slot->label->Hide(hidden);
                const char *string = FUN_001fecb4(text);
                Label *label = slot->label;
                label->text = string;
                label->dirty = 1;
                FUN_0010d4a8(label);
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
