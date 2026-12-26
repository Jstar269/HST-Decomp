/* HSTMATCH module=EBOOT.BIN start=0x002b2ec8 end=0x002b3370 symbol=FUN_002b2ec8 lang=c++ data=0x003030ac helpers=FUN_002b0640@0x002b0640-0x002b066c */
/* Reconstruction by an AI agent from the disassembly (row type from vec_push_back_elem100_002b3370.cpp); exact match verified; names and types await human review. */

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
extern int DAT_00302e24[];
void *FUN_000114c0(void *, int, unsigned);
char *FUN_000149a8(char *, const char *);
unsigned FUN_00014a40(const char *);
int FUN_0019319c(void);
Settings *FUN_0022cd60(void);
Spot *FUN_001930c4(int);
signed char FUN_0022ab44(int, int, int *);
int FUN_0022abdc(int, int, int *);
void FUN_0019335c(Npc **, Npc **, Spot *);
const char *FUN_001fea10(int, int, int);
void FUN_002b3370(RowVec *, const Row *);
void FUN_002b34fc(Row *, Row *);
static void FUN_002b0640(...) {}
}

/* Play level of the settings, limited to 0..2. */
static inline int Level()
{
    switch (FUN_0022cd60()->level) {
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
    FUN_002b34fc(first, last);
}
static inline void Sort(Row *first, Row *last)
{
    SortRows(first, last, RowLess());
}

/* Slot of the list a spot belongs to. */
static inline int KindSlot(int lobby)
{
    return DAT_00302e24[lobby - 1];
}

/* Fills the lists of characters per lobby, counts them, sorts each list and prints them to the debug log. */
extern "C" void FUN_002b2ec8(NpcList *self, Spot *)
{
    self->doneCount = 0;
    self->count = 0;
    for (int i = 0; i < NPC_KINDS; i++) {
        self->done[i] = 0;
        self->total[i] = 0;
    }
    int n = FUN_0019319c();
    int level = Level();
    for (int i = 0; i < n; i++) {
        Row row;
        FUN_000114c0(&row, 0, sizeof(Row));
        Spot *spot = FUN_001930c4(i);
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
        row.visits = FUN_0022ab44(spot->x, spot->y, 0);
        if (row.visits >= 4) {
            self->done[KindSlot(spot->lobby)]++;
            self->doneCount++;
        }
        self->total[KindSlot(spot->lobby)]++;
        int side = 0;
        row.result = FUN_0022abdc(spot->x, spot->y, &side);
        row.side = side;
        Npc *a = 0;
        Npc *b = 0;
        FUN_0019335c(&a, &b, spot);
        const char *name = 0;
        switch (a->kind) {
        case 1:
            name = FUN_001fea10(7, 0, spot->x);
            break;
        case 2:
        case 3:
            name = FUN_001fea10(12, 0, spot->x);
            break;
        }
        if (name && FUN_00014a40(name) < NAME_SIZE)
            FUN_000149a8(row.nameA.c, name);
        if (row.isPair) {
            switch (b->kind) {
            case 1:
                name = FUN_001fea10(7, 0, spot->nameB);
                break;
            case 2:
            case 3:
                name = FUN_001fea10(12, 0, spot->nameB);
                break;
            }
            if (name && FUN_00014a40(name) < NAME_SIZE)
                FUN_000149a8(row.nameB.c, name);
        }
        row.rankA = a->rank[level][0];
        if (row.isPair)
            row.rankB = b->rank[level][0];
        FUN_002b3370(&self->rows[KindSlot(spot->lobby)], &row);
    }
    for (int i = 0; i < NPC_KINDS; i++)
        Sort(self->rows[i].begin(), self->rows[i].end());
    for (int i = 0; i < NPC_KINDS; i++) {
        for (int j = 0; j < self->rows[i].Size(); j++) {
            FUN_002b0640("ID=%s, ", self->rows[i][j].id.c);
            FUN_002b0640("Idx=%d, ", self->rows[i][j].number);
            FUN_002b0640("Kakusi=%d, ", self->rows[i][j].hidden);
            FUN_002b0640("LobbyID=%d, ", self->rows[i][j].lobby);
            FUN_002b0640("RoomNo=%d\n", self->rows[i][j].room);
        }
    }
}
