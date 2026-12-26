/* HSTMATCH module=hstp_trans_main.prx start=0x001ba298 end=0x001ba5cc symbol=FUN_001ba298 lang=c++ */
/* Reconstruction by an AI agent: port of rule_menu_rows_001acc30.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `tiebreak = Value(tiebreak);` does nothing in the program; it only moves the stack slot of the tie-break. */
/* The assignment of the tie-break to itself has no effect, and the order in which the four settings are declared is chosen for the stack slots; the original source probably said something else here. */
/* Refreshes the rule page of the menu: the values of its three rows and the arrows beside the chosen one. */
struct Sprite {
    char pad00[0x24];
    int frame;                  /* 0x24 */
    int base_frame;             /* 0x28 */
};

struct TextItem {
    char pad000[0xf8];
    const char *text;           /* 0xf8 */
    char pad0fc[0x138 - 0xfc];
    int visible;                /* 0x138 */
    void SetText(const char *str);
};

struct Cursor {
    virtual void s0();
    virtual void Hide(int off);
};

struct IdList {
    int *data;
    int size;
    int cap;
};

/* One picked list: the selected index, the first visible row and the decided row. */
struct Pick {
    int cursor;
    int top;
    int unk8;
    int decided;
};

struct MenuState {
    int IdAt(int index);
    bool HasRow(int index) { return index < chara_ids.size; }
    char pad000[0x2c4];
    Pick chara;                 /* 0x2c4 */
    char pad2d4[0x2e0 - 0x2d4];
    int rule_row;               /* 0x2e0 */
    int games;                  /* 0x2e4 */
    int unk2e8;
    int sets;                   /* 0x2ec */
    int unk2f0;
    int tiebreak;               /* 0x2f4 */
    char pad2f8[0x300 - 0x2f8];
    Pick court;                 /* 0x300 */
    char pad310[0x378 - 0x310];
    IdList chara_ids;           /* 0x378 */
    IdList court_ids;           /* 0x384 */
};

struct Holder {
    Sprite *sprite;
    int unk4[4];
    void Hide(int off);
    void SetFrame(int n) { sprite->frame = sprite->base_frame + n; }
};

struct TextSlot {
    int unk0;
    TextItem *item;
    int unk8;
};

struct SpriteList {
    char pad00[0x10];
    Sprite **data;              /* 0x10 */
    int size;                   /* 0x14 */
    Sprite *operator[](unsigned i) { return data[i]; }
};

struct MenuPanel {
    char pad000[0x24];
    Holder items[106];          /* 0x24 */
    TextSlot texts[13];         /* 0x86c */
    int unk908;
    SpriteList *portraits;      /* 0x90c */
    int unk910;
    Cursor *cursor;             /* 0x914 */
};

extern "C" {
MenuState *FUN_001aa91c();
int FUN_00177234(int games);
int FUN_00177284(int sets);
void FUN_00105470(Sprite *sprite, int off);
void FUN_00111b58(Cursor *cursor, int index, int jump);
}

inline void Holder::Hide(int off) { FUN_00105470(sprite, off); }

static inline void ShowArrows(Holder *left, Holder *right, int value, int last)
{
    if (value <= 0) {
        left->Hide(0);
        right->Hide(1);
    } else if (value >= last) {
        left->Hide(1);
        right->Hide(0);
    } else {
        left->Hide(0);
        right->Hide(0);
    }
}

static inline int Value(const int &v) { return v; }

extern "C" void FUN_001ba298(MenuPanel *self, bool active)
{
    int games;
    int sets;
    int tiebreak;
    int cursor;
    MenuState *state = FUN_001aa91c();
    cursor = state->rule_row;
    games = state->games;
    sets = state->sets;
    tiebreak = state->tiebreak;
    for (int i = 0; i < 3; i++) {
        Holder *left = &self->items[14 + i * 2];
        Holder *right = &self->items[15 + i * 2];
        Holder *value = &self->items[20 + i];
        switch (i) {
        case 0:
            value->SetFrame(FUN_00177234(games));
            break;
        case 1:
            value->SetFrame(FUN_00177284(sets));
            break;
        case 2:
            tiebreak = Value(tiebreak);     /* no effect, see line 2 */
            value->SetFrame(tiebreak);
            break;
        }
        if (active) {
            if (cursor == i) {
                switch (i) {
                case 0:
                    ShowArrows(left, right, games, 2);
                    break;
                case 1:
                    ShowArrows(left, right, sets, 2);
                    break;
                case 2:
                    ShowArrows(left, right, tiebreak, 1);
                    break;
                }
            } else {
                left->Hide(1);
                right->Hide(1);
            }
        } else {
            left->Hide(1);
            right->Hide(1);
        }
    }
    if (active) {
        self->cursor->Hide(0);
        FUN_00111b58(self->cursor, cursor, 0);
    }
}
