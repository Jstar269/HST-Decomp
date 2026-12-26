/* HSTMATCH module=EBOOT.BIN start=0x002aa910 end=0x002aae5c symbol=FUN_002aa910 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { HISTORY_ROWS = 5, HISTORY_CELLS = 26, HISTORY_PLAYERS = 4, HISTORY_FIRST_PLAYER_CELL = 20 };

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));

/* Rectangle or numbered sprite of the page's layout. */
struct Sprite {
    char pad00[4];
    short left;                         /* 0x04 */
    short top;                          /* 0x06 */
    short right;                        /* 0x08 */
    short bottom;                       /* 0x0a */
    char pad0c[0x24 - 0xc];
    int tile;                           /* 0x24 */
    int shownTile;                      /* 0x28 */
};

struct Text {
    char pad00[0xf8];
    const char *text;                   /* 0x0f8 */
    char padfc[0x118 - 0xfc];
    unsigned shadow;                    /* 0x118 */
    int pad11c;
    Vec4 shadowColor;                   /* 0x120 */
    char pad130[8];
    int align;                          /* 0x138 */
};

struct TextCell { char unk0; char text[63]; };

struct IndexList { int *data; unsigned size; unsigned cap; };

struct Camera;

/* Page 3 of the VS history: its 26 sprites per kind, a grid of texts and one camera per player. */
struct HistoryPage {
    char pad0000[0x78];
    Sprite *sprite[136];                /* 0x0078 */
    char pad0298[0xe18 - 0x298];
    Text *cell[HISTORY_ROWS][HISTORY_CELLS]; /* 0x0e18 */
    char pad1020[0x103c - 0x1020];
    TextCell text[HISTORY_ROWS][HISTORY_CELLS]; /* 0x103c */
    char pad30bc[0x30c4 - 0x30bc];
    unsigned char side;                 /* 0x30c4 */
    unsigned char open;                 /* 0x30c5 */
    char pad30c6[2];
    int cursor;                         /* 0x30c8 */
    int top;                            /* 0x30cc */
    char pad30d0[0x30ec - 0x30d0];
    IndexList list[2];                  /* 0x30ec */
    char pad3104[0x3128 - 0x3104];
    Camera *camera[HISTORY_PLAYERS];    /* 0x3128 */
};

/* One player of a stored match (52 bytes). */
struct HistoryPlayer { char name[0x34]; };
struct HistoryEntry {
    int players;                        /* 0x00 */
    int self;                           /* 0x04 */
    HistoryPlayer player[HISTORY_PLAYERS]; /* 0x08 */
};
struct SpriteDef { int group; const char *name; int tile; };
struct PlayerOrder { int v[HISTORY_PLAYERS]; };
struct Game { char pad00000[0x87128]; char history[4]; };

extern Game *DAT_003415a8;
extern const char DAT_00300a90[];       /* "" */
extern SpriteDef DAT_003024e4[];
extern PlayerOrder DAT_00302bec;        /* 0, 2, 1, 3 */
extern "C" {
char *FUN_000149a8(char *, const char *);
void FUN_00022498(Vec4 *out, const Vec4 *v, float s);
void FUN_002aa3f0(IndexList *, HistoryPage *, int);
void FUN_00054554(IndexList *, int);
void FUN_0005bbd4(Camera *, float x, float y, float w, float h, float cx, float cy);
void FUN_0005bc58(Camera *);
void FUN_000ffb3c(Sprite *, int);
void FUN_0010d4a8(Text *);
int FUN_002af314(HistoryPlayer *);
HistoryEntry *FUN_002af32c(char *, int);
}

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
    return r;
}
static inline void SetShadow(Text *text, unsigned c)
{
    text->shadow = c;
    Vec4 v;
    v.x = (float)(c & 0xff);
    v.y = (float)((c >> 8) & 0xff);
    v.z = (float)((c >> 16) & 0xff);
    v.w = (float)((c >> 24) & 0xff);
    text->shadowColor = Scale(v, 0.008f);
}
static inline void SetTile(Sprite *s, int t) { s->tile = t; s->shownTile = t; }
static inline bool IsDoubles(const HistoryEntry *e) { return e->players >= 3; }

/* An unsigned char, not a bool: retail masks the result and tests it against zero. */
static inline unsigned char IsSingles(int d) { return (d != 0) ^ 1; }

/* Fills one row of the page from the stored match it shows: hides the sprites of the other kind of match, writes the
   players' names and marks and aims the cameras at their pictures. Returns 0 when the row is outside the list. */
extern "C" int FUN_002aa910(HistoryPage *self, int row)
{
    int cursor = self->open ? self->cursor : 0;
    int side = self->side;
    int index = row + (cursor + self->top);
    if (index < 0)
        return 0;
    if (index >= (int)self->list[(unsigned char)(side != 0 ^ 1)].size)
        return 0;
    PlayerOrder order;
    IndexList list;
    FUN_002aa3f0(&list, self, side);
    int id = list.data[row + (cursor + self->top)];
    FUN_00054554(&list, 0);
    HistoryEntry *entry = FUN_002af32c(DAT_003415a8->history, id);
    int frame = 106;
    int text = HISTORY_FIRST_PLAYER_CELL;
    int mark = 108;
    int doubles = IsDoubles(entry);
    if (doubles) {
        frame = 116;
        text = HISTORY_FIRST_PLAYER_CELL + 2;
        mark = 120;
    }
    for (int i = 106; i <= 135; i++)
        FUN_000ffb3c(self->sprite[i], 1);
    for (int i = HISTORY_FIRST_PLAYER_CELL; i <= HISTORY_CELLS - 1; i++)
        FUN_000149a8(self->text[row][i].text, DAT_00300a90);
    int first, last;
    if (!doubles) {
        first = 106;
        last = 115;
    } else {
        first = 116;
        last = 135;
    }
    for (; first <= last; first++)
        FUN_000ffb3c(self->sprite[first], 0);
    for (int i = 0; i < (IsSingles(doubles) == 0 ? HISTORY_PLAYERS : 2); i++) {
        order = DAT_00302bec;
        int p = doubles ? order.v[i] : i;
        HistoryPlayer *player = &entry->player[p];
        FUN_000ffb3c(self->sprite[frame + i], 0);
        FUN_000149a8(self->text[row][text + i].text, player->name);
        if (entry->self == p)
            SetShadow(self->cell[row][text + i], 0x80090961);
        else
            SetShadow(self->cell[row][text + i], 0x80141414);
        int tile = FUN_002af314(player);
        FUN_000ffb3c(self->sprite[mark + i], 0);
        SetTile(self->sprite[mark + i], tile + DAT_003024e4[mark + i].tile);
        Sprite *s = self->sprite[i + (doubles ? 132 : 114)];
        FUN_0005bbd4(self->camera[i], s->left + 2, s->top + 2, s->right - s->left - 4, s->bottom - s->top - 4, (s->right + s->left) / 2, (s->bottom + s->top) / 2);
        FUN_0005bc58(self->camera[i]);
    }
    for (int r = 0; r < HISTORY_ROWS; r++) {
        for (int c = 0; c < HISTORY_CELLS; c++) {
            Text *t = self->cell[r][c];
            if (t) {
                t->text = self->text[r][c].text;
                t->align = 1;
                FUN_0010d4a8(t);
            }
        }
    }
    return 1;
}
