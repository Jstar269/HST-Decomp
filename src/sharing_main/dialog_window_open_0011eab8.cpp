/* HSTMATCH module=hstp_trans_main.prx start=0x0011eab8 end=0x0011fc00 symbol=FUN_0011eab8 rodata=0x002d15a4 lang=c++ */
/* Reconstruction by an AI agent: port of dialog_window_open_001142b0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Opens the dialogue window with a text: sizes the frame round the text, then shows the cursor, the button help and the progress bar the kind of window needs. */
#pragma inline_depth(8)

#define TEXT_COLOR 0x80808080
#define FRAME_COLOR 0x60000000
#define BAR_HEIGHT 64

/* Kinds of window. */
enum { WINDOW_PLAIN, WINDOW_BIG, WINDOW_CONFIRM, WINDOW_CANCEL, WINDOW_PROGRESS, WINDOW_ICON, WINDOW_NEXT };

struct Tag {};

struct Vec4 { float x, y, z, w; };
struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Sprite {
    unsigned color;             /* 0x00 */
    short x0, y0, x1, y1;       /* 0x04 */
};

struct Key {
    short x, y;
    int unk04;
    int unk08;
};

struct KeyList {
    Key *data;
    int count;
    int capacity;
};

#include "hst/sprite_assert.h"

struct Pane {
    virtual void Release();
    virtual void SetMode(int mode);
    virtual void Update();
    virtual void Unused3();
    virtual void SetColor(unsigned color);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Reset();
    char pad04[0x10 - 4];
    Sprite **sprites;           /* 0x10 */
    int count;                  /* 0x14 */
    char pad18[0x60 - 0x18];
    float x, y;                 /* 0x60 */
    char pad68[0xd0 - 0x68];
    int changed;                /* 0xd0 */
    int unkd4;                  /* 0xd4 */
    int unkd8;                  /* 0xd8 */
    int key;                    /* 0xdc */
    int first_key, last_key;    /* 0xe0 */
    char pade8[2];
    unsigned char dirty;        /* 0xea */
    char padeb;
    short key_x, key_y;         /* 0xec */
    char padf0[0x110 - 0xf0];
    int unk110;                 /* 0x110 */
    unsigned char playing;      /* 0x114 */
    char pad115[0x120 - 0x115];
    KeyList keys;               /* 0x120 */

    Sprite *GetSprite(int sprite_index)
    {
        CHECK_SPRITE;
        return sprites[sprite_index];
    }
    Sprite *GetSprite(int sprite_index) const
    {
        CHECK_SPRITE_CONST;
        return sprites[sprite_index];
    }
    short Width() const { return GetSprite(2)->x1 - GetSprite(0)->x0; }
    short Height() const { return GetSprite(6)->y1 - GetSprite(0)->y0; }
};

struct Pulse {
    Pane *pane;                 /* 0x00 */
    virtual void Unused0();
    virtual void Reset();
    int counter;                /* 0x08 */
    int index;                  /* 0x0c */
};

struct NodeHead { char pad00[0x30]; };

/* Node of the window: its matrix is a base at 0x30. */
struct RootNode : NodeHead, Mat4 {
    char pad70[8];
    float alpha;                /* 0x78 */
};

struct BarHost { Pane *pane; };
struct ProgressBar { BarHost *host; };

struct Window {
    char pad00[4];
    RootNode **root;            /* 0x04 */
    char pad08[0x54 - 8];
    Pane *text;                 /* 0x54 */
    Pulse *cursor;              /* 0x58 */
    Pane *help;                 /* 0x5c */
    Pane *frame;                /* 0x60 */
    ProgressBar *bar;           /* 0x64 */
    unsigned kind;              /* 0x68 */
    unsigned flags;             /* 0x6c */
    float open;                 /* 0x70 */
    float scale_x, scale_y;     /* 0x74 */
    unsigned char confirmed;    /* 0x7c */
    unsigned char cancelled;    /* 0x7d */
    short help_width;           /* 0x7e */
    int icon;                   /* 0x80 */
    unsigned char advanced;     /* 0x84 */
    int closing;                /* 0x88 */
};

extern "C" {
extern Mat4 DAT_002cc260; /* identity */
extern int DAT_0037ffec;
void FUN_002c7790(int);
void FUN_00108f54(Window *, bool);
void FUN_00108dac(Window *);
void FUN_00116848(Pane *, int, short, const char *, const char *);
short FUN_0011fda0(Pane *);
short FUN_0011fd10(Pane *);
void FUN_001151c4(Pane *, short, short, short, short, short, short, int);
void FUN_00105470(Sprite *, int);
void FUN_0010e590(KeyList *, int, Tag);
void FUN_00111944(Pane *, short, short, int, unsigned char, int);
short FUN_0011fcec(Pane *, int);
void FUN_0011fce4(Pane *, int);
Sprite *FUN_0011fc88(Pane *, int);
void FUN_0011fc80(Sprite *);
void FUN_0011fc00(Sprite *, Sprite *);
void FUN_0011d678(ProgressBar *, int, short, short, int);
}

static inline void FitFrame(Pane *frame, Pane *text)
{
    short x = -(FUN_0011fda0(text) / 2) + 3;
    short y = -(FUN_0011fd10(text) / 2) + 2;
    FUN_001151c4(frame, x, y, FUN_0011fda0(text), FUN_0011fd10(text), 0, 0, 9);
    frame->SetColor(FRAME_COLOR);
}

/* Writes the text and lays the frame round it. */
static inline void SetText(Window *self, int width, short height, const char *text, const char *more)
{
    FUN_00116848(self->text, width, height, text, more);
    FitFrame(self->frame, self->text);
}

/* Shows one or two sprites of the button help side by side and returns their width. */
static inline int ShowHelp(Pane *help, int button, int label)
{
    int width = FUN_0011fcec(help, button);
    FUN_0011fce4(help, button);
    if (label >= 0) {
        FUN_0011fc80(FUN_0011fc88(help, label));
        FUN_0011fc00(FUN_0011fc88(help, label), FUN_0011fc88(help, button));
        width += FUN_0011fcec(help, label);
    }
    return width;
}

static inline void HideCursor(Pulse *cursor)
{
    FUN_00105470(cursor->pane->GetSprite(cursor->index), 1);
    FUN_00105470(cursor->pane->GetSprite(cursor->index + 1), 1);
}

static inline void Play(Pane *pane)
{
    pane->unkd8 = 0;
    pane->playing = 1;
}

static inline void ClearKeys(Pane *pane)
{
    pane->unk110 = 0;
    pane->key = 0;
    pane->key_x = 0;
    pane->key_y = 0;
    pane->changed = 0;
    FUN_0010e590(&pane->keys, pane->keys.count, Tag());
}

static inline int Limit(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

static inline void SetKey(Pane *pane, int key)
{
    int n = Limit(key, DAT_0037ffec, pane->last_key - pane->first_key);
    if (pane->key != n) {
        pane->changed = pane->keys.data[pane->key].x != pane->keys.data[n].x ? 3 : 0;
        pane->dirty = 1;
    }
    pane->key = n;
    pane->playing = 1;
}

extern "C" void FUN_0011eab8(Window *self, unsigned kind, const char *text, const char *more, unsigned flags)
{
    FUN_002c7790(6);
    FUN_00108f54(self, false);
    self->kind = kind;
    self->flags = flags;
    switch (self->kind) {
    case WINDOW_BIG:
        SetText(self, 0, 40, text, more);
        self->cursor->pane->SetMode(0);
        self->cursor->Reset();
        self->help->SetMode(1);
        self->bar->host->pane->SetMode(1);
        break;
    case WINDOW_NEXT: {
        Mat4 *matrix = *self->root;
        *matrix = DAT_002cc260;
        (*self->root)->r3.x = 240.0f;
        (*self->root)->r3.y = 136.0f;
        self->scale_x = 1.0f;
        self->scale_y = 1.0f;
    }
    case WINDOW_CONFIRM:
        SetText(self, 0, 32, text, more);
        self->cursor->pane->SetMode(0);
        self->cursor->Reset();
        HideCursor(self->cursor);
        Play(self->cursor->pane);
        ClearKeys(self->cursor->pane);
        FUN_00111944(self->cursor->pane, -50, 6, 0, 0, 3);
        SetKey(self->cursor->pane, 0);
        self->help->SetMode(1);
        FUN_00105470(self->help->GetSprite(0), 0);
        FUN_00105470(self->help->GetSprite(1), 0);
        self->help->GetSprite(0)->color = TEXT_COLOR;
        self->help->GetSprite(1)->color = TEXT_COLOR;
        self->help_width = ShowHelp(self->help, 0, -1);
        self->bar->host->pane->SetMode(1);
        break;
    case WINDOW_CANCEL:
    case WINDOW_ICON:
        SetText(self, 0, 32, text, more);
        self->cursor->pane->SetMode(1);
        self->help->SetMode(1);
        if (self->kind == WINDOW_ICON) {
            FUN_00105470(self->help->GetSprite(0), 0);
            FUN_00105470(self->help->GetSprite(1), 0);
            self->help->GetSprite(0)->color = TEXT_COLOR;
            self->help->GetSprite(1)->color = TEXT_COLOR;
            self->help_width = ShowHelp(self->help, 0, self->icon + 5);
        } else {
            FUN_00105470(self->help->GetSprite(2), 0);
            FUN_00105470(self->help->GetSprite(3), 0);
            self->help->GetSprite(2)->color = TEXT_COLOR;
            self->help->GetSprite(3)->color = TEXT_COLOR;
            self->help_width = ShowHelp(self->help, 2, 4);
        }
        self->bar->host->pane->SetMode(1);
        break;
    case WINDOW_PROGRESS:
        SetText(self, 128, 64, text, more);
        self->cursor->pane->SetMode(1);
        self->help->SetMode(1);
        FUN_00105470(self->help->GetSprite(2), 0);
        FUN_00105470(self->help->GetSprite(3), 0);
        self->help->GetSprite(2)->color = TEXT_COLOR;
        self->help->GetSprite(3)->color = TEXT_COLOR;
        self->help_width = ShowHelp(self->help, 2, 4);
        self->bar->host->pane->SetMode(0);
        self->bar->host->pane->Reset();
        FUN_0011d678(self->bar, 0, 0, 0, (int)(0.9f * (float)self->text->Width()));
        self->bar->host->pane->x = (float)-(self->text->Width() / 2);
        self->bar->host->pane->y = (float)(self->text->Height() / 2) - 64.0f;
        break;
    case WINDOW_PLAIN:
    default:
        SetText(self, 0, 0, text, more);
        self->cursor->pane->SetMode(1);
        self->help->SetMode(1);
        self->bar->host->pane->SetMode(1);
        break;
    }
    self->open = 0.0f;
    (*self->root)->r0.x = self->open * self->scale_x;
    (*self->root)->r1.y = self->open * self->scale_y;
    (*self->root)->alpha = self->open;
    FUN_00108dac(self);
    self->confirmed = 0;
    self->cancelled = 0;
    self->advanced = 0;
    self->closing = 0;
    self->icon = 0;
}
