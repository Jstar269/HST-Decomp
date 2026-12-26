/* HSTMATCH module=hstp_trans_main.prx start=0x002b910c end=0x002b9bac symbol=FUN_002b910c lang=c++ data=0x003aa0d4 */
/* Reconstruction by an AI agent: port of history_row_fill_002a9950.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/history_page.h"

typedef unsigned char u8;

struct Game { char pad00000[0x87128]; char history[4]; };

enum { HISTORY_NAMES, HISTORY_CHARAS, HISTORY_RESULTS };    /* HistoryPage::kind */
/* Sprites of one row, as indices into the sprite table; those of the players are for singles and doubles. */
enum {
    ROW_CURSOR = 38, ROW_FIRST = 39, ROW_ORDER = 93, ROW_DIGIT = 94, ROW_DIGITS = 95, ROW_HUNDRED = 96, ROW_FRAME = 97,
    ROW_EMPTY = 98, ROW_LEFT = 99, ROW_RIGHT = 100
};
enum { CHARA_MADE = 15, CHARA_MADE_BASE = 1000, LOOK_NONE = 9 };

extern "C" {
extern Game *DAT_003ea8e8;
extern const char DAT_003a9b2c[];       /* "" */
extern SpriteDef DAT_003ab5c0[];
int FUN_000143b0(char *, const char *, ...); /* sprintf */
char *FUN_000149a8(char *, const char *); /* strcpy */
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_000550a0(IndexList *, int);
void FUN_00105470(Sprite *, bool hidden);
void FUN_00116fd4(Number *, int);
const char *FUN_0020d1e0(int bank, int group, int index);
void FUN_002b9bac(IndexList *, HistoryPage *, bool);
int FUN_002b9c00(HistoryPage *, int row);
int FUN_002bec54(HistoryPlayer *);
HistoryEntry *FUN_002bec6c(char *, int);
}

static inline void SetTile(Sprite *s, int t)
{
    s->tile = t;
    s->shownTile = t;
}

/* The n-th stored match of the list the page shows. */
static inline int MatchAt(HistoryPage *self, bool side, int row, int cursor)
{
    IndexList list;
    FUN_002b9bac(&list, self, side);
    int id = list.data[row + (cursor + self->top)];
    FUN_000550a0(&list, 0);
    return id;
}

static inline Vec4 operator*(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline void SetShadow(Text *text, unsigned color, float r, float g, float b)
{
    text->shadow = color;
    text->shadowColor = Vec4(r, g, b, 128.0f) * 0.008f;
}

/* Fills one row of the page with a stored match: its number and, for each player, the name and rate or the character. Returns 0
   when the row is outside the list. */
extern "C" int FUN_002b910c(HistoryPage *self, int row)
{
    int cursor = self->open ? self->cursor : 0;
    bool side = self->side;
    int index = row + (cursor + self->top);
    if (index < 0)
        return 0;
    int size = (int)self->list[side ? 0 : 1].size;
    if (index >= size) {
        if (row == 0 && size == 0) {
            for (int i = ROW_CURSOR; i <= ROW_FRAME - 1; i++)
                FUN_00105470(self->match[row][i], 1);
            FUN_00105470(self->match[row][ROW_FRAME], 1);
            FUN_00105470(self->match[row][ROW_EMPTY], 0);
            FUN_00105470(self->match[row][ROW_LEFT], !side);
            FUN_00105470(self->match[row][ROW_RIGHT], side);
            return 1;
        }
        return 0;
    }
    int id = MatchAt(self, side, row, cursor);
    HistoryEntry *entry = FUN_002bec6c(DAT_003ea8e8->history, id);
    if (row == 0)
        self->first = entry;
    bool doubles = entry->kind >= 3;
    SetTile(self->match[row][ROW_ORDER], DAT_003ab5c0[ROW_ORDER].tile + (5 - entry->unk124));
    FUN_00105470(self->match[row][ROW_CURSOR], 0);
    FUN_00105470(self->match[row][ROW_ORDER], 0);
    FUN_00105470(self->match[row][ROW_FRAME], 0);
    self->match[row][ROW_FRAME]->color = doubles ? 0x800f467f : 0x80666616;
    FUN_00105470(self->match[row][ROW_EMPTY], 1);
    FUN_00105470(self->match[row][ROW_LEFT], !side);
    FUN_00105470(self->match[row][ROW_RIGHT], side);
    int number = row + (cursor + 1 + self->top);
    if (number >= 100) {
        FUN_00105470(self->match[row][ROW_DIGITS], 1);
        FUN_00105470(self->match[row][ROW_HUNDRED], 1);
        self->number[row]->Hide(1);
        FUN_00105470(self->match[row][ROW_DIGIT], 0);
    } else if (number >= 10) {
        FUN_00105470(self->match[row][ROW_DIGITS], 1);
        FUN_00105470(self->match[row][ROW_DIGIT], 1);
        FUN_00105470(self->match[row][ROW_HUNDRED], 0);
        self->number[row]->Hide(0);
        FUN_00116fd4(self->number[row], number);
    } else {
        FUN_00105470(self->match[row][ROW_HUNDRED], 1);
        self->number[row]->Hide(1);
        FUN_00105470(self->match[row][ROW_DIGIT], 1);
        FUN_00105470(self->match[row][ROW_DIGITS], 0);
        SetTile(self->match[row][ROW_DIGITS], DAT_003ab5c0[ROW_DIGITS].tile + number - 1);
    }
    for (int i = ROW_FIRST; i <= ROW_ORDER - 1; i++)
        FUN_00105470(self->match[row][i], 1);
    if (self->kind == HISTORY_CHARAS) {
        int first, last;
        if (!doubles) {
            first = 39;
            last = 56;
        } else {
            first = 57;
            last = 92;
        }
        for (int i = first; i <= last; i++)
            FUN_00105470(self->match[row][i], 0);
    }
    if (self->kind != HISTORY_NAMES && self->kind != HISTORY_CHARAS && self->kind == HISTORY_RESULTS)
        return FUN_002b9c00(self, row);
    int cellName = 2;
    int cellChara = 6;
    int cellRate = 4;
    int frame = 41;
    int face = 39;
    int rateFrame = 45;
    int grade = 43;
    int lookFrame = 51;
    int look = 53;
    int noLook = 55;
    if (doubles) {
        cellName = 8;
        cellChara = 16;
        cellRate = 12;
        frame = 61;
        face = 57;
        rateFrame = 69;
        grade = 65;
        lookFrame = 81;
        look = 85;
        noLook = 89;
    }
    for (int i = 0; i < (doubles ? 4 : 2); i++) {
        HistoryPlayer *player = &entry->player[i];
        if (self->kind == HISTORY_NAMES) {
            FUN_00105470(self->match[row][frame + i], 0);
            FUN_000149a8(self->text[row][cellName + i].text, player->name);
            FUN_000149a8(self->text[row][cellChara + i].text, DAT_003a9b2c);
            if (entry->self == i)
                SetShadow(self->cell[row][cellName + i], 0x80090961, 97.0f, 9.0f, 9.0f);
            else
                SetShadow(self->cell[row][cellName + i], 0x80141414, 20.0f, 20.0f, 20.0f);
            float rate = player->rate;
            int rank = FUN_002bec54(player);
            FUN_00105470(self->match[row][rateFrame + i], 0);
            FUN_000143b0(self->text[row][cellRate + i].text, "(%2.2f)", rate);
            FUN_00105470(self->match[row][grade + i], 0);
            SetTile(self->match[row][grade + i], DAT_003ab5c0[grade + i].tile + rank);
        } else if (self->kind == HISTORY_CHARAS) {
            int chara = player->chara;
            FUN_00105470(self->match[row][cellChara + i], 0);
            if (chara >= CHARA_MADE)
                FUN_000149a8(self->text[row][cellChara + i].text, FUN_0020d1e0(7, 0, chara - CHARA_MADE_BASE));
            else
                FUN_000149a8(self->text[row][cellChara + i].text, FUN_0020d1e0(12, 0, chara));
            if (entry->self == i)
                SetShadow(self->cell[row][cellChara + i], 0x80090961, 97.0f, 9.0f, 9.0f);
            else
                SetShadow(self->cell[row][cellChara + i], 0x80141414, 20.0f, 20.0f, 20.0f);
            FUN_000149a8(self->text[row][cellName + i].text, DAT_003a9b2c);
            if (chara >= CHARA_MADE) {
                FUN_00105470(self->match[row][face + i], 1);
            } else {
                FUN_00105470(self->match[row][face + i], 0);
                SetTile(self->match[row][face + i], DAT_003ab5c0[face + i].tile + chara);
            }
            FUN_00105470(self->match[row][rateFrame + i], 1);
            FUN_00105470(self->match[row][grade + i], 1);
            int worn = player->look;
            if (worn == LOOK_NONE) {
                FUN_00105470(self->match[row][noLook + i], 0);
                FUN_00105470(self->match[row][lookFrame + i], 1);
                FUN_00105470(self->match[row][look + i], 1);
            } else {
                FUN_00105470(self->match[row][noLook + i], 1);
                FUN_00105470(self->match[row][look + i], 0);
                SetTile(self->match[row][look + i], DAT_003ab5c0[look + i].tile + worn);
            }
        }
    }
    return 1;
}
