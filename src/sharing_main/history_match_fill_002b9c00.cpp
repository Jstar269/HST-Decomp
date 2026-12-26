/* HSTMATCH module=hstp_trans_main.prx start=0x002b9c00 end=0x002ba0cc symbol=FUN_002b9c00 lang=c++ */
/* Reconstruction by an AI agent: port of history_match_fill_002aa444.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

#include "hst/history_page.h"

struct CourtRecord { char pad00[10]; short place; };
struct CourtList;
struct Game { char pad00000[0x87128]; char history[4]; };

extern Game *DAT_003ea8e8;
extern const char DAT_003a9b2c[];       /* "" */
extern SpriteDef DAT_003ab5c0[];
extern CourtList *DAT_003f3b1c;
extern "C" {
char *FUN_000149a8(char *, const char *);
void FUN_002b9bac(IndexList *, HistoryPage *, int);
void FUN_000550a0(IndexList *, int);
void FUN_00105470(Sprite *, bool);
CourtRecord *FUN_00290230(CourtList *, int);
const char *FUN_0020d484(int);
HistoryEntry *FUN_002bec6c(char *, int);
}

static inline void SetTile(Sprite *s, int t) { s->tile = t; s->shownTile = t; }
static inline unsigned char Not(int v) { return (v != 0) ^ 1; }

/* The n-th stored match of the list the page shows. */
static inline int MatchAt(HistoryPage *self, int side, int row, int cursor)
{
    IndexList list;
    FUN_002b9bac(&list, self, side);
    int id = list.data[row + (cursor + self->top)];
    FUN_000550a0(&list, 0);
    return id;
}

/* Sprites of one match row, as indices into the sprite table. */
enum {
    MATCH_SETS_A = 1,
    MATCH_SETS_B = 3,
    MATCH_GAMES = 5,
    MATCH_DASH = 15,
    MATCH_LINE = 20,
    MATCH_FRAME_1 = 25,
    MATCH_FRAME_3 = 26,
    MATCH_FRAME_5 = 27,
    MATCH_RESULT = 28,
    MATCH_KIND = 29,
    MATCH_NAME = 32,
    MATCH_PLACE = 35,
    MATCH_COURT = 36
};

/* Fills one row of the page with the result of the stored match it shows: sets, games of each set, the names and the
   court. Returns 0 when the row is outside the list. */
extern "C" int FUN_002b9c00(HistoryPage *self, int row)
{
    int cursor = self->open ? self->cursor : 0;
    int side = self->side;
    int index = row + (cursor + self->top);
    if (index < 0)
        return 0;
    if (index >= (int)self->list[(unsigned char)(side != 0 ^ 1)].size)
        return 0;
    int id = MatchAt(self, side, row, cursor);
    HistoryEntry *entry = FUN_002bec6c(DAT_003ea8e8->history, id);
    int setsA = entry->sets[0];
    int setsB = entry->sets[1];
    int won = entry->lost == 0;
    bool ranked = entry->unk118 != 0 || entry->unk11c != 0;
    int name[2] = { 0 };
    name[0] = entry->name[0];
    name[1] = entry->name[1];
    int court = entry->court;
    int place = FUN_00290230(DAT_003f3b1c, court)->place;
    int sets = 1;
    for (int i = 0; i < HISTORY_SETS; i++) {
        if (entry->set[i].games[0] == 0 && entry->set[i].games[1] == 0)
            break;
        sets = i + 1;
    }
    SetTile(self->match[row][MATCH_SETS_A], DAT_003ab5c0[MATCH_SETS_A].tile + setsA);
    SetTile(self->match[row][MATCH_SETS_B], DAT_003ab5c0[MATCH_SETS_B].tile + setsB);
    FUN_00105470(self->match[row][MATCH_FRAME_1], sets != 1);
    FUN_00105470(self->match[row][MATCH_FRAME_3], sets != 2 && sets != 3);
    FUN_00105470(self->match[row][MATCH_FRAME_5], sets != 4 && sets != 5);
    for (int i = 0; i < HISTORY_SETS; i++) {
        for (int j = 0; j < 2; j++) {
            int k = j + i * 2;
            if (i < sets) {
                FUN_00105470(self->match[row][MATCH_GAMES + k], 0);
                SetTile(self->match[row][MATCH_GAMES + k], entry->set[i].games[j] + DAT_003ab5c0[MATCH_GAMES + k].tile);
            } else {
                FUN_00105470(self->match[row][MATCH_GAMES + k], 1);
            }
        }
        FUN_00105470(self->match[row][MATCH_DASH + i], i >= sets);
        FUN_00105470(self->match[row][MATCH_LINE + i], i >= sets - 1);
    }
    int result = Not(won);
    int kind = !ranked;
    SetTile(self->match[row][MATCH_RESULT], DAT_003ab5c0[MATCH_RESULT].tile + result);
    SetTile(self->match[row][MATCH_KIND], DAT_003ab5c0[MATCH_KIND].tile + kind);
    for (int i = 0; i < 2; i++) {
        if (name[i]) {
            FUN_00105470(self->match[row][MATCH_NAME + i], 0);
            FUN_000149a8(self->text[row][i].text, FUN_0020d484(name[i]));
        } else {
            FUN_00105470(self->match[row][MATCH_NAME + i], 1);
            FUN_000149a8(self->text[row][i].text, DAT_003a9b2c);
        }
    }
    SetTile(self->match[row][MATCH_COURT], DAT_003ab5c0[MATCH_COURT].tile + court - 1);
    SetTile(self->match[row][MATCH_PLACE], DAT_003ab5c0[MATCH_PLACE].tile + place);
    return 1;
}
