/* HSTMATCH module=hstp_trans_main.prx start=0x0020e710 end=0x0020f394 symbol=FUN_0020e710 lang=c++ rodata=0x002d9818 */
/* Reconstruction by an AI agent: port of regulation_fill_001fff40.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/game.h"

/* A picture; `frame` counts from `first`. */
struct Pic {
    char pad00[0x24];
    int frame;                          /* 0x24 */
    int first;                          /* 0x28 */
    void SetFrame(int n) { frame = first + n; }
};

extern "C" {
void FUN_00105470(Pic *, int);
void FUN_001055a4(Pic *, unsigned);
}

struct Pane {
    virtual void v0();
    virtual void Hide(int on);
};

struct UnitCell {
    Pic *pic;                           /* 0x00 */
    int v1, v2, v3, v4;
    void Show() { FUN_00105470(pic, 0); }
    void Hide() { FUN_00105470(pic, 1); }
    void SetFrame(int n) { pic->frame = pic->first + n; }
    void SetColor(unsigned color) { FUN_001055a4(pic, color); }
};

struct Label {
    virtual void v0();
    virtual void Hide(int on);
    char pad004[0xf8 - 4];
    const char *text;                   /* 0xf8 */
    char pad0fc[0x138 - 0xfc];
    int align;                          /* 0x138 */
    void SetText(const char *s, int a);
};

extern "C" void FUN_00113a50(Label *);

inline void Label::SetText(const char *s, int a)
{
    text = s;
    align = a;
    FUN_00113a50(this);
}

struct LabelCell {
    int v0;
    Label *label;                       /* 0x04 */
    int v2;
    void SetText(const char *text, int align) { label->SetText(text, align); }
};

/* Several pictures of which one is shown. */
struct PicList {
    virtual void v0();
    virtual void Hide(int on);
    char pad04[0x10 - 4];
    Pic **pics;                         /* 0x10 */
    int count;                          /* 0x14 */
    Pic *&At(unsigned i) { return pics[i]; }
    void Select(int n)
    {
        for (int i = 0; i < count; i++)
            FUN_00105470(At(i), i != n);
    }
};

struct PicListCell {
    int v0;
    PicList *list;                      /* 0x04 */
    int v2;
};

struct Entry {
    char pad00[0x20];
    unsigned short row;                 /* 0x20 */
    unsigned short column;              /* 0x22 */
};

/* What the menu shows: the rules of a match and its prize. */
struct Regulation {
    char pad00[0x22];
    short character;                    /* 0x22 */
    char pad24[5];
    unsigned char sets;                 /* 0x29 */
    unsigned char games;                /* 0x2a */
    unsigned char tieBreak;             /* 0x2b */
    signed char rule0;                  /* 0x2c */
    signed char rule1;                  /* 0x2d */
    char pad2e[0x5e - 0x2e];
    unsigned char prizeKind;            /* 0x5e */
    char pad5f[3];
    short prize;                        /* 0x62 */
};

struct Portrait {
    char pad00[0xa];
    short frame;                        /* 0x0a */
};

struct RegulationMenu {
    Regulation *source;                 /* 0x000 */
    void *layout;                       /* 0x004 */
    Pane *panes[10];                    /* 0x008 */
    UnitCell units[78];                 /* 0x030 */
    LabelCell labels[13];               /* 0x648 */
    PicListCell lists[3];               /* 0x6e4 */
    int unk708;
    int unk70c;
    int unk710;                         /* 0x710 */
    int unk714;                         /* 0x714 */
};

extern "C" {
extern const int DAT_00397210;          /* 0 */
extern const int DAT_00397214;
extern const int DAT_00397218;
extern const int DAT_0039721c;
extern Game *DAT_003f3474;
extern void *DAT_003f3b1c;
void FUN_0019fb6c(Entry **, Entry **, Regulation *);
void *FUN_00177d4c(void);
unsigned char FUN_001ce4f4(void *, unsigned, int);
const char *FUN_0020d1e0(int, int, int);
const char *FUN_0020d484(int);
void FUN_00227bb4(int *, int *, int);
void FUN_00227d2c(int *, int *, int);
void FUN_00227f3c(int *, int *, int);
int FUN_00227fc8(int);
unsigned FUN_0022810c(void);
int FUN_0023a2b0(int, int, int *);
int FUN_0023a3c0(int, int, int *);
int FUN_0023a7a8(int, int);
Portrait *FUN_00290230(void *, int);
void FUN_00108f54(void *, int);
}

static inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
static inline int ClampV(int v, int lo, int hi) { return v < lo ? lo : hi < v ? hi : v; }

/* false when there is no text to show */
static inline bool SetLabel(LabelCell &c, const char *text, int align)
{
    c.SetText(text, align);
    if (text == 0)
        return false;
    return true;
}

static inline void ShowPrize(RegulationMenu *self)
{
    UnitCell &kindMark = self->units[54];
    PicListCell &list1 = self->lists[1];
    PicListCell &list2 = self->lists[2];
    UnitCell &c56 = self->units[56];
    UnitCell &c57 = self->units[57];
    PicListCell &balls = self->lists[0];
    UnitCell &c58 = self->units[58];
    UnitCell &c59 = self->units[59];
    UnitCell &c60 = self->units[60];
    UnitCell &c61 = self->units[61];
    UnitCell &c62 = self->units[62];
    UnitCell &mark = self->units[55];
    unsigned kind = self->source->prizeKind;
    int prize = self->source->prize;
    int page = 0;
    int frame = 0;
    LabelCell &name = self->labels[12];
    balls.list->Hide(1);
    list1.list->Hide(1);
    list2.list->Hide(1);
    c56.Hide();
    c57.Hide();
    c58.Hide();
    c59.Hide();
    c60.Hide();
    c61.Hide();
    c62.Hide();
    self->units[63].Hide();
    self->units[64].Hide();
    name.label->Hide(1);
    mark.Hide();
    unsigned char state = FUN_001ce4f4(FUN_00177d4c(), kind, prize);
    if (state == 4 || state == 5)
        mark.Show();
    switch (kind) {
    case 1:
        kindMark.SetFrame(0);
        FUN_00227bb4(&page, &frame, prize);
        balls.list->Select(page);
        balls.list->pics[page]->SetFrame(frame);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(3, 0, prize), 0);
        break;
    case 2:
        kindMark.SetFrame(1);
        FUN_00227d2c(&page, &frame, prize);
        list1.list->Select(page);
        list1.list->pics[page]->SetFrame(frame);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(1, 0, prize), 0);
        break;
    case 3:
        kindMark.SetFrame(2);
        FUN_00227f3c(&page, &frame, prize);
        list2.list->Select(page);
        list2.list->pics[page]->SetFrame(frame);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(0, 0, prize), 0);
        break;
    case 4:
        kindMark.SetFrame(4);
        frame = FUN_00227fc8(prize);
        c56.SetFrame(frame);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(13, 0, prize), 0);
        break;
    case 6:
        kindMark.SetFrame(4);
        c57.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(5, 0, prize), 0);
        break;
    case 7:
        kindMark.SetFrame(4);
        c58.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(4, 0, prize), 0);
        break;
    case 8:
        c59.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(4, 1, prize), 0);
        break;
    case 9:
        kindMark.SetFrame(4);
        c60.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(4, 2, prize), 0);
        break;
    case 10:
        kindMark.SetFrame(4);
        c61.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(4, 3, prize), 0);
        break;
    case 11:
        kindMark.SetFrame(4);
        c62.SetFrame(prize);
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(4, 4, prize), 0);
        break;
    case 127:
        kindMark.Hide();
        name.label->Hide(0);
        name.SetText(FUN_0020d1e0(9, 5, 0), 0);
        break;
    }
}

/* Fills the regulation menu from the rules of a match. */
extern "C" void FUN_0020e710(RegulationMenu *self, Regulation *source)
{
    self->source = source;
    self->unk710 = 0;
    self->unk714 = 0;
    Entry *left = 0;
    Entry *right = 0;
    FUN_0019fb6c(&left, &right, self->source);
    FUN_00108f54(self->layout, 0);
    int isFree = (unsigned char)FUN_0023a7a8(left->row, left->column);
    int price = FUN_0023a3c0(left->row, left->column, 0);
    int status = 0;
    int unit = 100;
    int digits = -1;
    int level = ClampV(FUN_0023a2b0(left->row, left->column, &status) - 1, DAT_00397210, DAT_00397214);
    UnitCell &free0 = self->units[41];
    UnitCell &free1 = self->units[42];
    UnitCell &stars = self->units[53];
    free0.Hide();
    free1.Hide();
    stars.Hide();
    for (int i = 0; i < 3; i++)
        self->units[43 + i].Hide();
    if (isFree) {
        free0.Show();
        free1.Show();
    } else {
        stars.Show();
        switch (level) {
        case 0:
            stars.SetFrame(5);
            break;
        case 1:
            stars.SetFrame(4);
            break;
        case 2:
            stars.SetFrame(3);
            break;
        case 3:
            stars.SetFrame(2);
            break;
        case 4:
            stars.SetFrame(1);
            break;
        case 5:
            stars.SetFrame(0);
            break;
        default:
            stars.SetFrame(0);
            break;
        }
        for (int i = 0; i < 3; i++) {
            UnitCell &cell = self->units[43 + i];
            int digit = price / unit;
            if (digit == 0 && i < 2 && digits < 0) {
                cell.Hide();
            } else {
                if (digits < 0)
                    digits = 3 - i;
                cell.Show();
                cell.SetFrame(digit);
                if (status)
                    cell.SetColor(FUN_0022810c());
                else
                    cell.SetColor(0x80808080);
            }
            price %= unit;
            unit /= 10;
        }
    }
    self->units[46].SetFrame(self->source->sets);
    self->units[47].SetFrame(self->source->games);
    UnitCell &tie = self->units[50];
    switch (self->source->tieBreak) {
    case 1:
        tie.SetFrame(1);
        break;
    default:
        tie.SetFrame(0);
        break;
    }
    LabelCell &text0 = self->labels[10];
    LabelCell &text1 = self->labels[11];
    UnitCell &mark0 = self->units[51];
    UnitCell &mark1 = self->units[52];
    SetLabel(text0, FUN_0020d484(self->source->rule0), 1);
    SetLabel(text1, FUN_0020d484(self->source->rule1), 1);
    if (self->source->rule0 == 0)
        mark0.Hide();
    else
        mark0.Show();
    if (self->source->rule1 == 0)
        mark1.Hide();
    else
        mark1.Show();
    const short &character = self->source->character;
    int face = (short)Clamp(self->source->character, DAT_00397218, DAT_0039721c);
    Portrait *portrait = FUN_00290230(DAT_003f3b1c, character);
    UnitCell &picture = self->units[48];
    UnitCell &name = self->units[49];
    if (self->source->character == 0) {
        picture.SetFrame(face);
        name.Hide();
    } else if (portrait != 0) {
        picture.SetFrame(face);
        name.SetFrame(portrait->frame);
    } else {
        picture.Hide();
        name.Hide();
    }
    ShowPrize(self);
    if (!DAT_003f3474->unkc4) {
        self->units[0].SetFrame(1);
        self->panes[1]->Hide(1);
    } else {
        self->units[0].SetFrame(0);
        self->panes[1]->Hide(0);
    }
}
