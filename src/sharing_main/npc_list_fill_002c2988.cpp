/* HSTMATCH module=hstp_trans_main.prx start=0x002c2988 end=0x002c2e30 symbol=FUN_002c2988 lang=c++ data=0x003ac2f8 helpers=FUN_002c0090@0x002c0090-0x002c00bc */
/* Reconstruction by an AI agent: port of npc_list_fill_002b2ec8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

#include "hst/npc_list.h"

#define NAME_SIZE 0x21

struct Npc {
    char pad00[0xe];
    unsigned char kind;       /* 0x0e */
    char pad0f[0x7d - 0xf];
    unsigned char rank[3][3]; /* 0x7d first index: play level */
};

struct Settings {
    char pad000[0x138];
    int level; /* 0x138 */
};

extern "C" {
extern int DAT_003ac02c[];
void *FUN_000114c0(void *, int, unsigned);
char *FUN_000149a8(char *, const char *);
unsigned FUN_00014a40(const char *);
int FUN_0019f9ac(void);
Settings *FUN_0023ce60(void);
Spot *FUN_0019f8d4(int);
signed char FUN_0023a2b0(int, int, int *);
int FUN_0023a3c0(int, int, int *);
void FUN_0019fb6c(Npc **, Npc **, Spot *);
const char *FUN_0020d1e0(int, int, int);
void FUN_002c2e30(RowVec *, const Row *);
void FUN_002c2fbc(Row *, Row *);
static void FUN_002c0090(...) {}
}

/* Play level of the settings, limited to 0..2. */
static inline int Level()
{
    switch (FUN_0023ce60()->level) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

/* Orders the rows of a list. */
struct RowLess {};
static inline void SortRows(Row *first, Row *last, RowLess)
{
    FUN_002c2fbc(first, last);
}
static inline void Sort(Row *first, Row *last)
{
    SortRows(first, last, RowLess());
}

/* Slot of the list a spot belongs to. */
static inline int KindSlot(int lobby)
{
    return DAT_003ac02c[lobby - 1];
}

/* Fills the lists of characters per lobby, counts them, sorts each list and prints them to the debug log. */
extern "C" void FUN_002c2988(NpcList *self, Spot *)
{
    self->doneCount = 0;
    self->count = 0;
    for (int i = 0; i < NPC_KINDS; i++) {
        self->done[i] = 0;
        self->total[i] = 0;
    }
    int n = FUN_0019f9ac();
    int level = Level();
    for (int i = 0; i < n; i++) {
        Row row;
        FUN_000114c0(&row, 0, sizeof(Row));
        Spot *spot = FUN_0019f8d4(i);
        if (spot->lobby == 0)
            continue;
        FUN_000149a8(row.id.c, spot->id);
        row.number = i;
        row.lobby = spot->lobby;
        row.room = spot->room;
        self->count++;
        row.unk50 = spot->unk31;
        row.hidden = spot->hidden;
        if (spot->isPair == 0)
            row.isPair = 0;
        else
            row.isPair = 1;
        row.visits = FUN_0023a2b0(spot->x, spot->y, 0);
        if (row.visits >= 4) {
            self->done[KindSlot(spot->lobby)]++;
            self->doneCount++;
        }
        self->total[KindSlot(spot->lobby)]++;
        int side = 0;
        row.result = FUN_0023a3c0(spot->x, spot->y, &side);
        row.side = side;
        Npc *a = 0;
        Npc *b = 0;
        FUN_0019fb6c(&a, &b, spot);
        const char *name = 0;
        switch (a->kind) {
        case 1:
            name = FUN_0020d1e0(7, 0, spot->x);
            break;
        case 2:
        case 3:
            name = FUN_0020d1e0(12, 0, spot->x);
            break;
        }
        if (name && FUN_00014a40(name) < NAME_SIZE)
            FUN_000149a8(row.nameA.c, name);
        if (row.isPair) {
            switch (b->kind) {
            case 1:
                name = FUN_0020d1e0(7, 0, spot->nameB);
                break;
            case 2:
            case 3:
                name = FUN_0020d1e0(12, 0, spot->nameB);
                break;
            }
            if (name && FUN_00014a40(name) < NAME_SIZE)
                FUN_000149a8(row.nameB.c, name);
        }
        row.rankA = a->rank[level][0];
        if (row.isPair)
            row.rankB = b->rank[level][0];
        FUN_002c2e30(&self->rows[KindSlot(spot->lobby)], &row);
    }
    for (int i = 0; i < NPC_KINDS; i++)
        Sort(self->rows[i].begin(), self->rows[i].end());
    for (int i = 0; i < NPC_KINDS; i++) {
        for (int j = 0; j < self->rows[i].Size(); j++) {
            FUN_002c0090("ID=%s, ", self->rows[i][j].id.c);
            FUN_002c0090("Idx=%d, ", self->rows[i][j].number);
            FUN_002c0090("Kakusi=%d, ", self->rows[i][j].hidden);
            FUN_002c0090("LobbyID=%d, ", self->rows[i][j].lobby);
            FUN_002c0090("RoomNo=%d\n", self->rows[i][j].room);
        }
    }
}
