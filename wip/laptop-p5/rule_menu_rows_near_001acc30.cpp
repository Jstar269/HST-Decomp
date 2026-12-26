/* HSTMATCH module=EBOOT.BIN start=0x001acc30 end=0x001acf64 symbol=FUN_001acc30 lang=c++ */
/* From the draft of lane lib (Claude Opus 5.6), wip/laptop-p5/rule_menu_rows_001acc30.cpp; p5 changed `int cursor` to `short cursor`; NOT exact: 9 words differ. */
/* 0x1acc68: game `lw v1,736(v0)`, here `lh`: the short type is probably wrong, it only moves a spill slot.
   Spill slots, game: value offset 48, cursor 52, tie-break 56; here tie-break 48, cursor 52, offset 56
   (0x1acc84, 0x1acc8c, 0x1accb8, 0x1acd28, 0x1acd58, 0x1acd74, 0x1acee4, 0x1acef4).
   With `int cursor` (lane lib's file) the load is right and 11 words differ.
   No effect: all declaration orders of the four settings and several assignment orders, places of the
   loop variables, other types, accessor methods, the row, switch or arrows as inline functions. */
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
MenuState *FUN_0019d474();
int FUN_0016b070(int games);
int FUN_0016b0c0(int sets);
void FUN_000ffb3c(Sprite *sprite, int off);
void FUN_0010b980(Cursor *cursor, int index, int jump);
}

inline void Holder::Hide(int off) { FUN_000ffb3c(sprite, off); }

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

extern "C" void FUN_001acc30(MenuPanel *self, bool active)
{
    MenuState *state = FUN_0019d474();
    short cursor = state->rule_row;
    int games = state->games;
    int sets = state->sets;
    int tiebreak = state->tiebreak;
    for (int i = 0; i < 3; i++) {
        Holder *left = &self->items[14 + i * 2];
        Holder *right = &self->items[15 + i * 2];
        Holder *value = &self->items[20 + i];
        switch (i) {
        case 0:
            value->SetFrame(FUN_0016b070(games));
            break;
        case 1:
            value->SetFrame(FUN_0016b0c0(sets));
            break;
        case 2:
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
        FUN_0010b980(self->cursor, cursor, 0);
    }
}
// NEAR 11 of 205 words (11 aligned, length 205) (lane lib, 2026-12-25): only the stack slots of three spilled values: retail has the byte offset of the value cell at 48, the cursor at 52 and the tie-break at 56; ours 52, 56, 48. Declaration order, const, references, a local struct, inline helpers and other loop forms do not move them; a short cursor gives 9 words. The twin 001ba298 has the same bytes.
