/* HSTMATCH module=hstp_trans_main.prx start=0x0011fec8 end=0x001204a4 symbol=FUN_0011fec8 lang=c++ rodata=0x002d0050 */
/* Reconstruction by an AI agent: port of pause_menu_update_001150d8.cpp from the other module with its assertions; exact match verified; names and types await human review. */
/* One frame of the dialogue window: takes the next queued command while the window is hidden, watches the confirm, cancel and page buttons, and places the window's panes from the sprite sizes with an eased opening. */
#pragma exceptions off

#define SPRITE_FRAME 0
#define SPRITE_RIGHT 2
#define SPRITE_BOTTOM 6
#define PAD_CONFIRM 0x2000
#define PAD_CANCEL 0x4000
#define EASE_RATE 0.75f
#define EASE_LIMIT 0.025f

extern "C" float fabsf(float);

extern "C" void FUN_00110f4c(const char *format, ...);

struct Tag {};

struct Sprite {
    char pad00[4];
    short left, top;                    /* 0x04 */
    short right, bottom;                /* 0x08 */
    char pad0c[2];
    unsigned short flags;               /* 0x0e */
    bool IsHidden() const { return (flags & 3) != 0; }
};

struct Layout {
    char pad00[0x10];
    Sprite **sprite;                    /* 0x10 */
    int sprite_count;                   /* 0x14 */
    Sprite *GetSprite(int sprite_index) const
    {
        if (!(sprite_index >= 0 && sprite_index < sprite_count)) {
            FUN_00110f4c("assertion \"%s\" failed: file \"%s\", line %d\n", "sprite_index >= 0 && sprite_index < GetSpriteNum()", "sprite.h", 1019);
            for (;;) {
            }
        }
        return sprite[sprite_index];
    }
};

struct Node {
    char pad00[0x30];
    float scale_x;                      /* 0x30 */
    char pad34[0x44 - 0x34];
    float scale_y;                      /* 0x44 */
    char pad48[0x60 - 0x48];
    float x, y;                         /* 0x60 */
    char pad68[0x78 - 0x68];
    float alpha;                        /* 0x78 */
};

struct Pane {
    Node *node;                         /* 0x00 */
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Hide();                /* slot 0x10 */
};

struct Command { int word[4]; };

struct CommandIter {
    Command *ptr;
    Command &operator*() const { return *ptr; }
};

struct CommandQueue;

struct PadState {
    char pad00[0x8b];
    signed char unk8b_0 : 2;            /* 0x8b */
    signed char confirm : 2;
    signed char cancel : 2;
    bool ConfirmHeld() const { return confirm != 0; }
    bool CancelHeld() const { return cancel != 0; }
    bool ConfirmFree() const { return !ConfirmHeld(); }
    bool CancelFree() const { return !CancelHeld(); }
};

struct SoundTable;
struct Tutorial;
struct Window;

extern Tutorial *DAT_003ea914;
extern PadState *DAT_003751d4;
extern SoundTable *DAT_003eaad8;

extern "C" {
bool FUN_0019cf34(Tutorial *);
void FUN_001210b8(CommandQueue *, CommandIter, Tag);
void FUN_0011eab8(Window *, int, int, int, int);
void FUN_0001e7ac();
bool FUN_0001eb98();
void FUN_0001eb84();
void FUN_00108a2c(Window *);
int FUN_001bfc3c(SoundTable **, int);
void FUN_0001dc34(PadState *, unsigned);
void FUN_0001de88(PadState *, int, int);
void FUN_00108dac(Window *);
}

struct CommandQueue {
    Command *data;
    int count;
    int capacity;
    CommandIter begin()
    {
        CommandIter it;
        it.ptr = data;
        return it;
    }
    void erase(CommandIter pos)
    {
        CommandIter it = pos;
        FUN_001210b8(this, it, Tag());
    }
    void pop_front() { erase(begin()); }
};

struct Window {
    char pad00[4];
    Node **root;                        /* 0x04 */
    char pad08[0x54 - 0x8];
    Layout *layout;                     /* 0x54 */
    Pane *cursor;                       /* 0x58 */
    Node *text;                         /* 0x5c */
    char pad60[4];
    Node ***name;                       /* 0x64 */
    int kind;                           /* 0x68 */
    unsigned flags;                     /* 0x6c */
    float open;                         /* 0x70 */
    float scale_x, scale_y;             /* 0x74 */
    unsigned char confirmed;            /* 0x7c */
    unsigned char cancelled;            /* 0x7d */
    short text_width;                   /* 0x7e */
    char pad80[4];
    unsigned char advanced;             /* 0x84 */
    int closing;                        /* 0x88 */
    CommandQueue queue;                 /* 0x8c */
};

static inline float Approach(float value, float goal)
{
    float d = goal - value;
    if (fabsf(d) >= EASE_LIMIT)
        value = value + EASE_RATE * d;
    return value;
}

static inline short SpriteWidth(const Layout *layout, int from, int to) { return layout->GetSprite(to)->right - layout->GetSprite(from)->left; }
static inline short SpriteHeight(const Layout *layout, int from, int to) { return layout->GetSprite(to)->bottom - layout->GetSprite(from)->top; }

extern "C" void FUN_0011fec8(Window *self)
{
    if (self->layout->GetSprite(SPRITE_FRAME)->IsHidden() && self->queue.count
        && (!DAT_003ea914 || FUN_0019cf34(DAT_003ea914))) {
        Command command = *self->queue.begin();
        self->queue.pop_front();
        FUN_0011eab8(self, command.word[0], command.word[1], command.word[2], command.word[3]);
        return;
    }
    if ((self->flags & 8) && self->closing > 0) {
        self->closing++;
        if (self->flags & 4)
            FUN_0001e7ac();
        if (self->closing > 3)
            self->closing = 0;
        return;
    }
    self->confirmed = 0;
    self->cancelled = 0;
    self->advanced = 0;
    if (self->layout->GetSprite(SPRITE_FRAME)->IsHidden()) {
        self->cursor->Hide();
        return;
    }
    if (self->flags & 4)
        FUN_0001e7ac();
    bool locked = FUN_0001eb98();
    if (locked)
        FUN_0001eb84();
    FUN_00108a2c(self);
    if (self->kind == 2 || self->kind == 5) {
        if (DAT_003751d4->ConfirmFree()) {
            self->confirmed = 1;
            self->closing = 1;
            FUN_001bfc3c(&DAT_003eaad8, 3);
            FUN_0001dc34(DAT_003751d4, PAD_CONFIRM);
            FUN_0001de88(DAT_003751d4, PAD_CONFIRM, 1);
        }
    } else if (self->kind == 6) {
        if (DAT_003751d4->ConfirmFree()) {
            self->advanced = 1;
            self->closing = 1;
            FUN_001bfc3c(&DAT_003eaad8, 3);
            FUN_0001dc34(DAT_003751d4, PAD_CONFIRM);
            FUN_0001de88(DAT_003751d4, PAD_CONFIRM, 1);
        }
    } else if (self->kind == 3 || self->kind == 4) {
        if (DAT_003751d4->CancelFree()) {
            self->cancelled = 1;
            self->closing = 1;
            FUN_001bfc3c(&DAT_003eaad8, 4);
            FUN_0001dc34(DAT_003751d4, PAD_CANCEL);
            FUN_0001de88(DAT_003751d4, PAD_CANCEL, 1);
        }
    }
    if (locked)
        FUN_0001e7ac();
    short width = SpriteWidth(self->layout, SPRITE_FRAME, SPRITE_RIGHT);
    short height = SpriteHeight(self->layout, SPRITE_FRAME, SPRITE_BOTTOM);
    int half = height / 2;
    self->cursor->node->y = (float)half - 44.0f;
    self->text->x = (float)(-self->text_width / 2);
    self->text->y = (float)half - 36.0f;
    (**self->name)->x = 0.9f * (float)width / -2.0f;
    (**self->name)->y = (float)half - 72.0f;
    self->open = Approach(self->open, 1.0f);
    (*self->root)->scale_x = self->open * self->scale_x;
    (*self->root)->scale_y = self->open * self->scale_y;
    (*self->root)->alpha = self->open;
    FUN_00108dac(self);
}
