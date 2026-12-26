/* HSTMATCH module=hstp_trans_main.prx start=0x0024038c end=0x002411d0 symbol=FUN_0024038c lang=c++ data=0x0039bf04 */
/* Reconstruction by an AI agent: port of option_rows_update_0023028c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/option_rows.h"

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

/* Text and its colours. */
struct OptionText {
    char pad[0xf8];
    const char *text;    /* 0xf8 */
    char padfc[0x118 - 0xfc];
    unsigned color;      /* 0x118 */
    int pad11c;
    Vec4 light;          /* 0x120 the colour again, scaled */
    char pad130[0x138 - 0x130];
    int unk138;          /* 0x138 */
};

/* Rectangle of the layout. */
struct PaneItem {
    unsigned color;      /* 0x00 */
    short x0, y0, x1, y1; /* 0x04 */
    char pad0c[0x24 - 0x0c];
    int frame;           /* 0x24 */
    int first;           /* 0x28 */
};

struct ItemEntry {
    int pane, id, frame;
};

struct Profile {
    char pad00[0x20];
    char name[1];        /* 0x20 */
};

extern "C" {
extern const int DAT_0039bbf4[];        /* row of each line of the full list */
extern const int DAT_0039bc28[];        /* the same for the short list */
extern const int DAT_0039bc40[];        /* help text of each row */
extern const int DAT_0039bc7c[];        /* help text of each choice of row 2 */
extern const int DAT_0039bc88[];        /* number of each judge */
extern int DAT_0039bd3c, DAT_0039bd40;  /* last costume numbers of the first two groups */
extern const char DAT_0039bdfc[];       /* "" */
extern ItemEntry DAT_0039b878[];
extern char DAT_003eaad8[];
extern char DAT_003f368c[2][256];
extern char DAT_003f388c[];
extern Profile *DAT_003ea8e8;
float fabsf(float);
float FUN_0000bf4c(float);
int FUN_000143b0(char *, const char *, ...);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_000550a0(ChoiceList *, char flag);
void FUN_000d8ff4(ChoiceList *, const int *first, const int *last, ChoiceTag);
int FUN_00103cc8(void);
void FUN_00105470(PaneItem *, bool);
void FUN_00111aa4(OptionList *, int, int);
void FUN_00113a50(OptionText *);
void FUN_0011988c(HelpLine *, const char *text, int force);
void FUN_0016a7f4(SaveObj *);
void FUN_001bfc3c(char *, int);
const char *FUN_0020d1e0(int bank, int group, int index);
void FUN_0023e120(OptionRows *);
}

/* Copy of a list. */
struct ChoiceCopy : ChoiceList {
    ChoiceCopy(const ChoiceList &from)
    {
        ChoiceTag tag;
        data = 0;
        size = 0;
        cap = 0;
        FUN_000d8ff4(this, from.data, from.data + from.size, tag);
    }
    int &operator[](unsigned n) { return data[n]; }
    ~ChoiceCopy() { FUN_000550a0(this, 0); }
};

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline void SetColor(OptionText *text, unsigned color)
{
    text->color = color;
    Vec4 v;
    v.x = (float)(color & 0xff);
    v.y = (float)(color >> 8 & 0xff);
    v.z = (float)(color >> 16 & 0xff);
    v.w = (float)(color >> 24 & 0xff);
    text->light = Scale(v, 0.008f);
}

static inline void SetText(OptionText *text, const char *s, int mode)
{
    text->text = s;
    text->unk138 = mode;
    FUN_00113a50(text);
}

static inline void SetFrame(PaneItem *item, int n)
{
    item->frame = n;
    item->first = n;
}

static inline void MoveX(PaneItem *item, float x)
{
    short now = (short)(int)x;
    short old = item->x0;
    item->x0 = now;
    item->x1 += (short)(now - old);
}

static inline void MoveY(PaneItem *item, float y)
{
    short now = (short)(int)y;
    short old = item->y0;
    item->y0 = now;
    item->y1 += (short)(now - old);
}

static inline void MakeClear(PaneItem *item) { item->color &= 0xffffff; }

#define RowOfLine(self, line) ((self)->shortList ? DAT_0039bc28[line] : DAT_0039bbf4[line])

static inline int RowCount(OptionRows *self)
{
    if (self->shortList)
        return OPTION_LINES;
    int count = -!(FUN_00103cc8() != 0);
    return count + OPTION_ROWS;
}

static inline bool Off(int x)
{
    if (!x)
        return true;
    return false;
}

/* Per-frame update of the option screen: reads the pad, then writes the lines that are on the screen. */
extern "C" void FUN_0024038c(OptionRows *self)
{
    int cursor = self->cursor;
    int shown = self->shown;
    FUN_0023e120(self);
    if (cursor != self->cursor) {
        FUN_001bfc3c(DAT_003eaad8, 1);
        if (self->help) {
            int row = RowOfLine(self, self->cursor);
            if (self->enabled[row]) {
                if (row == 2)
                    FUN_0011988c(self->help, FUN_0020d1e0(18, 19, DAT_0039bc7c[self->value[row]]), 0);
                else
                    FUN_0011988c(self->help, FUN_0020d1e0(18, 19, DAT_0039bc40[row]), 0);
            } else {
                FUN_0011988c(self->help, FUN_0020d1e0(18, 20, 0), 0);
            }
        }
    }
    if (shown != self->shown)
        FUN_00111aa4(self->list, self->shown, 2);
    float dy = 8.0f * fabsf(FUN_0000bf4c(0.2f * (float)self->scrollTime));
    float dx = 6.0f * fabsf(FUN_0000bf4c(0.2f * (float)self->choiceTime));
    FUN_00105470(self->item[OPTION_ITEM_UP], self->top == 0);
unsigned count = RowCount(self);
    FUN_00105470(self->item[OPTION_ITEM_DOWN], (unsigned)self->top == count - OPTION_LINES);
    MoveY(self->item[OPTION_ITEM_UP], (float)self->upY - dy);
    MoveY(self->item[OPTION_ITEM_DOWN], (float)self->downY + dy);
    for (int i = 0; i < OPTION_LINES; i++) {
        int row = RowOfLine(self, i + self->top);
        ChoiceCopy values(self->choices[row]);
        ChoiceCopy names(self->names[row]);
        int value = self->value[row];
        int enabled = self->enabled[row];
        FUN_00105470(self->item[OPTION_ITEM_BASE + i], 1);
        FUN_00105470(self->item[OPTION_ITEM_BASE2 + i], 1);
        FUN_00105470(self->item[OPTION_ITEM_FRAME + i], 0);
        FUN_00105470(self->item[OPTION_ITEM_MARK + i], 1);
        if (enabled) {
            if (row == 4 || row == 6) {
                int number = values[value];
                int slot = row != 4;
                if (row == 4) {
                    FUN_000143b0(DAT_003f368c[slot], "%d", number);
                    SetText(self->text[i], DAT_003f368c[slot], 1);
                } else {
                    int name;
                    int n;
                    if (number <= DAT_0039bd3c) {
                        n = number;
                        name = 19;
                    } else if (number <= DAT_0039bd40) {
                        n = number - DAT_0039bd3c;
                        name = 20;
                    } else {
                        n = number - DAT_0039bd40;
                        name = 21;
                    }
                    FUN_000143b0(DAT_003f368c[slot], "%s  %d", FUN_0020d1e0(19, 6, name), n);
                    SetText(self->text[i], DAT_003f368c[slot], 1);
                }
            } else if (row == 3) {
                FUN_000143b0(DAT_003f388c, "%s", DAT_003ea8e8->name);
                SetText(self->text[i], DAT_003f388c, 1);
            } else if (row == 5) {
                int judge = values[value];
                if (judge < 15)
                    SetText(self->text[i], FUN_0020d1e0(12, 0, judge), 1);
                else
                    SetText(self->text[i], FUN_0020d1e0(5, 2, DAT_0039bc88[judge - 15]), 1);
            } else {
                SetText(self->text[i], FUN_0020d1e0(19, 6, values[value]), 1);
            }
            SetText(self->text[OPTION_LINES + i], DAT_0039bdfc, 0);
            SetFrame(self->item[OPTION_ITEM_FRAME + i],
                     DAT_0039b878[OPTION_ITEM_FRAME + i].frame + (i == self->shown ? 1 : -3) - 1);
            FUN_00105470(self->item[OPTION_ITEM_PLAIN + i], i != self->shown);
            FUN_00105470(self->item[OPTION_ITEM_CHOSEN + i], i == self->shown);
            SetFrame(self->item[OPTION_ITEM_PLAIN + i], row + DAT_0039b878[OPTION_ITEM_PLAIN + i].frame);
            SetFrame(self->item[OPTION_ITEM_CHOSEN + i], row + DAT_0039b878[OPTION_ITEM_CHOSEN + i].frame);
        } else {
            SetText(self->text[i], DAT_0039bdfc, 0);
            SetText(self->text[OPTION_LINES + i], DAT_0039bdfc, 0);
            SetFrame(self->item[OPTION_ITEM_FRAME + i], DAT_0039b878[OPTION_ITEM_FRAME + i].frame - 1);
            FUN_00105470(self->item[OPTION_ITEM_PLAIN + i], 1);
            FUN_00105470(self->item[OPTION_ITEM_CHOSEN + i], 1);
        }
        if (i == self->shown) {
            int left = value != 0;
            int right = value != values.size - 1;
            if (row == 4) {
                right = self->numberArrows;
                left = right;
            }
unsigned char locked = !enabled;
            bool hide = true;
            if (!locked && !Off(left))
                hide = false;
            FUN_00105470(self->item[OPTION_ITEM_LEFT + i], hide);
            FUN_00105470(self->item[OPTION_ITEM_RIGHT + i], locked || !right);
            MoveX(self->item[OPTION_ITEM_LEFT + i], (float)self->leftX - dx);
            MoveX(self->item[OPTION_ITEM_RIGHT + i], (float)self->rightX + dx);
            FUN_00105470(self->item[OPTION_ITEM_LOCK + i], !enabled);
            MakeClear(self->item[OPTION_ITEM_BASE + i]);
            MakeClear(self->item[OPTION_ITEM_BASE2 + i]);
            if (enabled) {
                if (row == 4 || row == 5 || row == 6)
                    SetColor(self->text[i], 0x80252525);
                else if (values[value] == 0)
                    SetColor(self->text[i], 0x80000064);
                else if (values[value] == 1)
                    SetColor(self->text[i], 0x80640000);
                else
                    SetColor(self->text[i], 0x80252525);
                switch (row) {
                case 6:
                case 5:
                case 4:
                    break;
                default:
                    if (values[value] == 16) {
                        SetText(self->text[i], DAT_0039bdfc, 0);
                        SetText(self->text[OPTION_LINES + i], FUN_0020d1e0(19, 6, values[value]), 0);
                        SetColor(self->text[OPTION_LINES + i], 0x80252525);
                        FUN_00105470(self->item[OPTION_ITEM_MARK + i], 0);
                        FUN_00105470(self->item[OPTION_ITEM_MARK + i], 0);
                    } else {
                        SetText(self->text[OPTION_LINES + i], DAT_0039bdfc, 0);
                    }
                    break;
                }
            }
        } else {
            FUN_00105470(self->item[OPTION_ITEM_LEFT + i], 1);
            FUN_00105470(self->item[OPTION_ITEM_RIGHT + i], 1);
            FUN_00105470(self->item[OPTION_ITEM_LOCK + i], 1);
            MakeClear(self->item[OPTION_ITEM_BASE + i]);
            MakeClear(self->item[OPTION_ITEM_BASE2 + i]);
            if (enabled) {
                if (row == 4 || row == 5 || row == 6)
                    SetColor(self->text[i], 0x80252525);
                else if (values[value] == 0)
                    SetColor(self->text[i], 0x80000064);
                else if (values[value] == 1)
                    SetColor(self->text[i], 0x80640000);
                else
                    SetColor(self->text[i], 0x80252525);
                switch (row) {
                case 6:
                case 5:
                case 4:
                    break;
                default:
                    if (values[value] == 16) {
                        SetText(self->text[i], DAT_0039bdfc, 0);
                        SetText(self->text[OPTION_LINES + i], FUN_0020d1e0(19, 6, values[value]), 0);
                        SetColor(self->text[OPTION_LINES + i], 0x80252525);
                        FUN_00105470(self->item[OPTION_ITEM_MARK + i], 1);
                    } else {
                        SetText(self->text[OPTION_LINES + i], DAT_0039bdfc, 0);
                    }
                    break;
                }
            }
        }
    }
    self->scrollTime++;
    self->choiceTime++;
    if (self->save)
        FUN_0016a7f4(self->save);
}
