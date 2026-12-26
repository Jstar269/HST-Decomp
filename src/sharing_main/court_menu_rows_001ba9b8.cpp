/* HSTMATCH module=hstp_trans_main.prx start=0x001ba9b8 end=0x001bac6c symbol=FUN_001ba9b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Refreshes the court list page of the menu: the caption, the nine court rows and the three marks of a real court. */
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
    bool HasCourt(int index) { return index < court_ids.size; }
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
int FUN_001b1fc0(MenuState *state, int index);
const char *FUN_0020d1e0(int group, int sub, int id);
void FUN_00105470(Sprite *sprite, int off);
void FUN_00113a50(TextItem *item);
void FUN_00111b58(Cursor *cursor, int index, int jump);
}

inline void Holder::Hide(int off) { FUN_00105470(sprite, off); }

inline void TextItem::SetText(const char *str)
{
    text = str;
    visible = 1;
    FUN_00113a50(this);
}

static inline void ShowCourt(Holder *name, int court, bool any)
{
    name->Hide(0);
    if (any)
        name->SetFrame(8);
    else
        name->SetFrame(court);
}

static inline int IdAt(int index) { return FUN_001b1fc0(FUN_001aa91c(), index); }

extern "C" void FUN_001ba9b8(MenuPanel *self, bool active)
{
    int cursor = FUN_001aa91c()->court.cursor;
    int top = FUN_001aa91c()->court.top;
    int id = FUN_001b1fc0(FUN_001aa91c(), cursor);
    int decided = FUN_001aa91c()->court.decided;
    int count = FUN_001aa91c()->court_ids.size;
    bool random = id == -1;
    TextSlot *caption = &self->texts[0];

    if (random)
        caption->item->SetText(FUN_0020d1e0(19, 0, 5));
    else
        caption->item->SetText(FUN_0020d1e0(5, 0, id));
    for (int i = 0; i < 9; i++) {
        Holder *name = &self->items[71 + i];
        Holder *mark = &self->items[62 + i];
        if (FUN_001aa91c()->HasCourt(top + i)) {
            const int n = top + i;
            int court;
            const bool isRandom = (court = FUN_001b1fc0(FUN_001aa91c(), n)) == -1;
            name->Hide(0);
            if (isRandom)
                name->SetFrame(8);
            else
                name->SetFrame(court);
            if (decided == top + i) {
                mark->Hide(0);
                mark->SetFrame(0);
            } else {
                mark->Hide(0);
                mark->SetFrame(1);
            }
        } else {
            name->Hide(1);
            mark->Hide(1);
        }
    }
    Holder *frame = &self->items[58];
    Holder *left = &self->items[59];
    Holder *right = &self->items[60];
    if (active) {
        frame->Hide(0);
        if (random) {
            left->Hide(1);
            right->Hide(1);
        } else {
            left->Hide(0);
            right->Hide(0);
        }
    } else {
        frame->Hide(1);
        left->Hide(1);
        right->Hide(1);
    }
    if (active) {
        self->cursor->Hide(0);
        FUN_00111b58(self->cursor, cursor - top, 0);
    }
}
