/* HSTMATCH module=EBOOT.BIN start=0x0023028c end=0x002310d0 symbol=FUN_0023028c lang=c++ data=0x002f3640 */
/* Reconstruction by an AI agent from the disassembly (screen of option_rows_step_0022e020.cpp); exact match verified; names and types await human review. */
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
extern const int DAT_002f3330[];        /* row of each line of the full list */
extern const int DAT_002f3364[];        /* the same for the short list */
extern const int DAT_002f337c[];        /* help text of each row */
extern const int DAT_002f33b8[];        /* help text of each choice of row 2 */
extern const int DAT_002f33c4[];        /* number of each judge */
extern int DAT_002f3478, DAT_002f347c;  /* last costume numbers of the first two groups */
extern const char DAT_002f3538[];       /* "" */
extern ItemEntry DAT_002f2fb4[];
extern char DAT_0034179c[];
extern char DAT_0034a35c[2][256];
extern char DAT_0034a55c[];
extern Profile *DAT_003415a8;
float fabsf(float);
float FUN_0000bf34(float);
int FUN_000143b0(char *, const char *, ...);
void FUN_00022498(Vec4 *, const Vec4 *, float);
void FUN_00054554(ChoiceList *, char flag);
void FUN_000d5304(ChoiceList *, const int *first, const int *last, ChoiceTag);
int FUN_000fe430(void);
void FUN_000ffb3c(PaneItem *, bool);
void FUN_0010b8cc(OptionList *, int, int);
void FUN_0010d4a8(OptionText *);
void FUN_00110a78(HelpLine *, const char *text, int force);
void FUN_0015e268(SaveObj *);
void FUN_001b1c44(char *, int);
const char *FUN_001fea10(int bank, int group, int index);
void FUN_0022e020(OptionRows *);
}

/* Copy of a list. */
struct ChoiceCopy : ChoiceList {
    ChoiceCopy(const ChoiceList &from)
    {
        ChoiceTag tag;
        data = 0;
        size = 0;
        cap = 0;
        FUN_000d5304(this, from.data, from.data + from.size, tag);
    }
    int &operator[](unsigned n) { return data[n]; }
    ~ChoiceCopy() { FUN_00054554(this, 0); }
};

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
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
    FUN_0010d4a8(text);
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

#define RowOfLine(self, line) ((self)->shortList ? DAT_002f3364[line] : DAT_002f3330[line])

static inline int RowCount(OptionRows *self)
{
    if (self->shortList)
        return OPTION_LINES;
    int count = -!(FUN_000fe430() != 0);
    return count + OPTION_ROWS;
}

static inline bool Off(int x)
{
    if (!x)
        return true;
    return false;
}

/* Per-frame update of the option screen: reads the pad, then writes the lines that are on the screen. */
extern "C" void FUN_0023028c(OptionRows *self)
{
    int cursor = self->cursor;
    int shown = self->shown;
    FUN_0022e020(self);
    if (cursor != self->cursor) {
        FUN_001b1c44(DAT_0034179c, 1);
        if (self->help) {
            int row = RowOfLine(self, self->cursor);
            if (self->enabled[row]) {
                if (row == 2)
                    FUN_00110a78(self->help, FUN_001fea10(18, 19, DAT_002f33b8[self->value[row]]), 0);
                else
                    FUN_00110a78(self->help, FUN_001fea10(18, 19, DAT_002f337c[row]), 0);
            } else {
                FUN_00110a78(self->help, FUN_001fea10(18, 20, 0), 0);
            }
        }
    }
    if (shown != self->shown)
        FUN_0010b8cc(self->list, self->shown, 2);
    float dy = 8.0f * fabsf(FUN_0000bf34(0.2f * (float)self->scrollTime));
    float dx = 6.0f * fabsf(FUN_0000bf34(0.2f * (float)self->choiceTime));
    FUN_000ffb3c(self->item[OPTION_ITEM_UP], self->top == 0);
unsigned count = RowCount(self);
    FUN_000ffb3c(self->item[OPTION_ITEM_DOWN], (unsigned)self->top == count - OPTION_LINES);
    MoveY(self->item[OPTION_ITEM_UP], (float)self->upY - dy);
    MoveY(self->item[OPTION_ITEM_DOWN], (float)self->downY + dy);
    for (int i = 0; i < OPTION_LINES; i++) {
        int row = RowOfLine(self, i + self->top);
        ChoiceCopy values(self->choices[row]);
        ChoiceCopy names(self->names[row]);
        int value = self->value[row];
        int enabled = self->enabled[row];
        FUN_000ffb3c(self->item[OPTION_ITEM_BASE + i], 1);
        FUN_000ffb3c(self->item[OPTION_ITEM_BASE2 + i], 1);
        FUN_000ffb3c(self->item[OPTION_ITEM_FRAME + i], 0);
        FUN_000ffb3c(self->item[OPTION_ITEM_MARK + i], 1);
        if (enabled) {
            if (row == 4 || row == 6) {
                int number = values[value];
                int slot = row != 4;
                if (row == 4) {
                    FUN_000143b0(DAT_0034a35c[slot], "%d", number);
                    SetText(self->text[i], DAT_0034a35c[slot], 1);
                } else {
                    int name;
                    int n;
                    if (number <= DAT_002f3478) {
                        n = number;
                        name = 19;
                    } else if (number <= DAT_002f347c) {
                        n = number - DAT_002f3478;
                        name = 20;
                    } else {
                        n = number - DAT_002f347c;
                        name = 21;
                    }
                    FUN_000143b0(DAT_0034a35c[slot], "%s  %d", FUN_001fea10(19, 6, name), n);
                    SetText(self->text[i], DAT_0034a35c[slot], 1);
                }
            } else if (row == 3) {
                FUN_000143b0(DAT_0034a55c, "%s", DAT_003415a8->name);
                SetText(self->text[i], DAT_0034a55c, 1);
            } else if (row == 5) {
                int judge = values[value];
                if (judge < 15)
                    SetText(self->text[i], FUN_001fea10(12, 0, judge), 1);
                else
                    SetText(self->text[i], FUN_001fea10(5, 2, DAT_002f33c4[judge - 15]), 1);
            } else {
                SetText(self->text[i], FUN_001fea10(19, 6, values[value]), 1);
            }
            SetText(self->text[OPTION_LINES + i], DAT_002f3538, 0);
            SetFrame(self->item[OPTION_ITEM_FRAME + i],
                     DAT_002f2fb4[OPTION_ITEM_FRAME + i].frame + (i == self->shown ? 1 : -3) - 1);
            FUN_000ffb3c(self->item[OPTION_ITEM_PLAIN + i], i != self->shown);
            FUN_000ffb3c(self->item[OPTION_ITEM_CHOSEN + i], i == self->shown);
            SetFrame(self->item[OPTION_ITEM_PLAIN + i], row + DAT_002f2fb4[OPTION_ITEM_PLAIN + i].frame);
            SetFrame(self->item[OPTION_ITEM_CHOSEN + i], row + DAT_002f2fb4[OPTION_ITEM_CHOSEN + i].frame);
        } else {
            SetText(self->text[i], DAT_002f3538, 0);
            SetText(self->text[OPTION_LINES + i], DAT_002f3538, 0);
            SetFrame(self->item[OPTION_ITEM_FRAME + i], DAT_002f2fb4[OPTION_ITEM_FRAME + i].frame - 1);
            FUN_000ffb3c(self->item[OPTION_ITEM_PLAIN + i], 1);
            FUN_000ffb3c(self->item[OPTION_ITEM_CHOSEN + i], 1);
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
            FUN_000ffb3c(self->item[OPTION_ITEM_LEFT + i], hide);
            FUN_000ffb3c(self->item[OPTION_ITEM_RIGHT + i], locked || !right);
            MoveX(self->item[OPTION_ITEM_LEFT + i], (float)self->leftX - dx);
            MoveX(self->item[OPTION_ITEM_RIGHT + i], (float)self->rightX + dx);
            FUN_000ffb3c(self->item[OPTION_ITEM_LOCK + i], !enabled);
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
                        SetText(self->text[i], DAT_002f3538, 0);
                        SetText(self->text[OPTION_LINES + i], FUN_001fea10(19, 6, values[value]), 0);
                        SetColor(self->text[OPTION_LINES + i], 0x80252525);
                        FUN_000ffb3c(self->item[OPTION_ITEM_MARK + i], 0);
                        FUN_000ffb3c(self->item[OPTION_ITEM_MARK + i], 0);
                    } else {
                        SetText(self->text[OPTION_LINES + i], DAT_002f3538, 0);
                    }
                    break;
                }
            }
        } else {
            FUN_000ffb3c(self->item[OPTION_ITEM_LEFT + i], 1);
            FUN_000ffb3c(self->item[OPTION_ITEM_RIGHT + i], 1);
            FUN_000ffb3c(self->item[OPTION_ITEM_LOCK + i], 1);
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
                        SetText(self->text[i], DAT_002f3538, 0);
                        SetText(self->text[OPTION_LINES + i], FUN_001fea10(19, 6, values[value]), 0);
                        SetColor(self->text[OPTION_LINES + i], 0x80252525);
                        FUN_000ffb3c(self->item[OPTION_ITEM_MARK + i], 1);
                    } else {
                        SetText(self->text[OPTION_LINES + i], DAT_002f3538, 0);
                    }
                    break;
                }
            }
        }
    }
    self->scrollTime++;
    self->choiceTime++;
    if (self->save)
        FUN_0015e268(self->save);
}
