/* HSTMATCH module=EBOOT.BIN start=0x002adfc4 end=0x002ae670 symbol=FUN_002adfc4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (history data of history_set_comment, vs_history_data.cpp per the Sharing assert strings); exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" {
extern Session *DAT_00338af0;
extern Game *DAT_003386b0;
extern Rules *DAT_00338b44;
extern Save *DAT_003415a8;
extern Setup DAT_003417b8;
SlotInfo *FUN_0008882c(Game *);
char *FUN_000c4ba0(Session *, int);
void *FUN_000114c0(void *, int, unsigned);
char *FUN_000149a8(char *, const char *);
bool FUN_002ade24(const Id *, const Id *);
int FUN_002ade48(const Key *, const Key *);
int FUN_001ef2d8(Prize *);
int FUN_001bc128(int);
int FUN_001bc130(int, int, int);
int FUN_001bc050(int);
int FUN_001bc058(int, int, int);
}

static inline Prize *GetPrize() { return DAT_003386b0->prize; }

static inline Peer *PeerOf(int index) { return (Peer *)FUN_000c4ba0(DAT_00338af0, index); }

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline const Stats &StatsOf(const Stats *stats, int i) { return stats[i]; }

static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }

static inline int GetOthers(int *others)
{
    int own = FUN_0008882c(DAT_003386b0)->index;
    int count = 0;
    for (int i = 0; i < (DAT_00338b44->singles ? 2 : 4); i++) {
        if (i != own && !DAT_003417b8.slot[i].computer)
            others[count++] = i;
    }
    return count;
}

static inline int FindOpponent(const Key *key, const Id *id)
{
    History *history = &DAT_003415a8->history;
    int found = -1;
    for (int i = 0; i < history->opponentCount; i++) {
        if (FUN_002ade24(&history->opponent[i].user.id, id) &&
            FUN_002ade48(&history->opponent[i].user.key, key)) {
            found = i;
            break;
        }
    }
    return found;
}

extern "C" {
extern u8 DAT_003386b8;
extern int DAT_0034a678;
extern int DAT_00302d74, DAT_00302d78, DAT_00302d7c, DAT_00302d80, DAT_00302d84;
extern int DAT_00302d88, DAT_00302d8c, DAT_00302d90, DAT_00302d94;
u16 FUN_002adec4(int *, int *);
}

static inline bool IsOnlineMatch()
{
    return DAT_003386b8 != 0 && DAT_00338af0 != 0 && DAT_0034a678 == 0x44 && !DAT_003417b8.unk06;
}

static inline void CountRank(MatchRecord *record, int rank)
{
    switch (rank) {
    case 3:
    case 4:
    case 5:
        record->good++;
        break;
    default:
        record->bad++;
        break;
    }
}

static inline void SetRatio(float *ratio, int a, int b)
{
    if (b == 0)
        *ratio = 0.0f;
    else
        *ratio = (float)a / (float)b;
}

static inline void ServeRate(float *rate, int all, int hits, const Stats *stats)
{
    hits += FUN_001bc128(stats->unk18);
    all += FUN_001bc130(stats->unk1c, stats->unk20, stats->unk24);
    SetRatio(rate, hits, all);
}

static inline void ReturnRate(float *rate, int all, int hits, const Stats *stats)
{
    hits += FUN_001bc050(stats->unk28);
    all += FUN_001bc058(stats->unk38, stats->unk3c, stats->unk40);
    SetRatio(rate, hits, all);
}

/* The same for a stored 16-bit number. */
static inline int ClampShort(short v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

/* Fills the player's record of an online match from the save data and the match that has just ended. */
extern "C" void FUN_002adfc4(int *done)
{
    if (IsOnlineMatch()) {
        int index = FUN_0008882c(DAT_003386b0)->index;
        MatchRecord *record = &PeerOf(index)->record;
        Save *save = DAT_003415a8;
        History *history = &save->history;
        Slot *slot = &DAT_003417b8.slot[index];
        Prize *prize = GetPrize();
        SaveBody *body = &save->body;
        FUN_000114c0(record, 0, sizeof(MatchRecord));
        record->user.id = save->id;
        record->user.key = save->key;
        if (prize->hasRating)
            record->rating = prize->rating;
        else
            record->rating = body->rating;
        record->matches = history->matches;
        if (DAT_003417b8.won)
            record->matches = Clamp(record->matches + 1, DAT_00302d74, DAT_00302d78);
        record->wins = Clamp(history->wins + 1, DAT_00302d7c, DAT_00302d80);
        FUN_000149a8(record->comment, history->comment);
        int others[4] = {0};
        int count = GetOthers(others);
        record->opponents = history->opponents;
        for (int i = 0; i < count; i++) {
            const Id *id = &DAT_003417b8.slot[others[i]].user.id;
            const Key *key = &DAT_003417b8.slot[others[i]].user.key;
            if (FindOpponent(key, id) < 0)
                record->opponents++;
        }
        int matches = Min(history->matchCount, DAT_00302d84);
        record->good = 0;
        record->bad = 0;
        for (int i = 0; i < matches; i++)
            CountRank(record, history->match[i].rank);
        CountRank(record, FUN_001ef2d8(prize));
        const Stats *stats = &StatsOf(prize->stats, index);
        ServeRate(&record->serveRate, history->serves, history->serveHits, stats);
        ReturnRate(&record->returnRate, history->returns, history->returnHits, stats);
        int row, col;
        u16 best = FUN_002adec4(&record->row, &record->col);
        row = (short)ClampShort(slot->chara, DAT_00302d88, DAT_00302d8c);
        col = (short)ClampShort(slot->costume, DAT_00302d90, DAT_00302d94);
        u16 uses = history->grid[row][col];
        uses = uses < 0xffff ? uses + 1 : uses;
        if (uses >= best) {
            record->row = row;
            record->col = col;
        }
        record->valid = 1;
        *done = 1;
    }
}
