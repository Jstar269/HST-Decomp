/* HSTMATCH module=hstp_trans_main.prx start=0x001ba5cc end=0x001ba9b8 symbol=FUN_001ba5cc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Refreshes the character list page of the menu: portrait, the two star rows, the six name rows and the scroll arrows. */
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

struct CharaParam {
    char pad00[0xa];
    short unka;                 /* 0x0a */
    short stars_a;              /* 0x0c */
    short stars_b;              /* 0x0e */
};

struct CharaTable;

extern "C" {
MenuState *FUN_001aa91c();
int FUN_001b1fa8(MenuState *state, int index);
CharaParam *FUN_00290230(CharaTable *table, int id);
void FUN_00105470(Sprite *sprite, int off);
void FUN_00111b58(Cursor *cursor, int index, int jump);
}
extern int DAT_00389a30;
extern int DAT_00389a34;
extern int DAT_00389a38;
extern int DAT_00389a3c;
extern CharaTable *DAT_003f3b1c;

inline void Holder::Hide(int off) { FUN_00105470(sprite, off); }

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

inline int MenuState::IdAt(int index) { return FUN_001b1fa8(this, index); }

extern "C" void FUN_001ba5cc(MenuPanel *self, bool active)
{
    int cursor = FUN_001aa91c()->chara.cursor;
    int top = FUN_001aa91c()->chara.top;
    int decided = FUN_001aa91c()->chara.decided;
    int count = FUN_001aa91c()->chara_ids.size;
    int id = FUN_001b1fa8(FUN_001aa91c(), cursor);
    int index = Clamp(id - 1, DAT_00389a30, DAT_00389a34);
    CharaParam *param = FUN_00290230(DAT_003f3b1c, id);
    int stars_a = param->stars_a;
    int stars_b = param->stars_b;
    int unka = param->unka;

    SpriteList *portraits = self->portraits;
    for (int i = 0; i < portraits->size; i++)
        FUN_00105470((*portraits)[i], i != index);
    for (int i = 0; i < 5; i++) {
        Holder *star = &self->items[26 + i];
        if (i < stars_a)
            star->Hide(0);
        else
            star->Hide(1);
    }
    for (int i = 0; i < 5; i++) {
        Holder *star = &self->items[31 + i];
        if (i < stars_b)
            star->Hide(0);
        else
            star->Hide(1);
    }
    Holder *mark = &self->items[37];
    mark->Hide(0);
    mark->SetFrame(unka);
    for (int i = 0; i < 6; i++) {
        Holder *name = &self->items[50 + i];
        Holder *on = &self->items[38 + i];
        Holder *off = &self->items[44 + i];
        if (FUN_001aa91c()->HasRow(top + i)) {
            const int n = top + i;
            int frame = Clamp(FUN_001aa91c()->IdAt(n) - 1, DAT_00389a38, DAT_00389a3c);
            name->Hide(0);
            name->SetFrame(frame);
            if (decided == top + i) {
                on->Hide(0);
                off->Hide(1);
            } else {
                on->Hide(1);
                off->Hide(0);
            }
        } else {
            name->Hide(1);
            on->Hide(1);
            off->Hide(1);
        }
    }
    if (active) {
        self->cursor->Hide(0);
        FUN_00111b58(self->cursor, cursor - top, 0);
    }
    Holder *up = &self->items[56];
    Holder *down = &self->items[57];
    if (active) {
        if (top > 0)
            up->Hide(0);
        else
            up->Hide(1);
        bool more = FUN_001aa91c()->HasRow(top + 6);
        if (!more)
            down->Hide(1);
        else
            down->Hide(0);
    } else {
        up->Hide(1);
        down->Hide(1);
    }
}
