/* HSTMATCH module=hstp_trans_main.prx start=0x002bd7ec end=0x002bde98 symbol=FUN_002bd7ec lang=c++ */
/* Reconstruction by an AI agent: port of online_record_fill_002adfc4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" {
extern Session *DAT_003e1e30;
extern Game *DAT_003e19f0;
extern Rules *DAT_003e1e84;
extern Save *DAT_003ea8e8;
extern Setup DAT_003eaaf0;
SlotInfo *FUN_00089f84(Game *);
char *FUN_000c8538(Session *, int);
void *FUN_000114c0(void *, int, unsigned);
char *FUN_000149a8(char *, const char *);
bool FUN_002bd64c(const Id *, const Id *);
int FUN_002bd670(const Key *, const Key *);
int FUN_001fd6d4(Prize *);
int FUN_001c9f10(int);
int FUN_001c9f18(int, int, int);
int FUN_001c9e38(int);
int FUN_001c9e40(int, int, int);
}

static inline Prize *GetPrize() { return DAT_003e19f0->prize; }

static inline Peer *PeerOf(int index) { return (Peer *)FUN_000c8538(DAT_003e1e30, index); }

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline const Stats &StatsOf(const Stats *stats, int i) { return stats[i]; }

static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }

static inline int GetOthers(int *others)
{
    int own = FUN_00089f84(DAT_003e19f0)->index;
    int count = 0;
    for (int i = 0; i < (DAT_003e1e84->singles ? 2 : 4); i++) {
        if (i != own && !DAT_003eaaf0.slot[i].computer)
            others[count++] = i;
    }
    return count;
}

static inline int FindOpponent(const Key *key, const Id *id)
{
    History *history = &DAT_003ea8e8->history;
    int found = -1;
    for (int i = 0; i < history->opponentCount; i++) {
        if (FUN_002bd64c(&history->opponent[i].user.id, id) &&
            FUN_002bd670(&history->opponent[i].user.key, key)) {
            found = i;
            break;
        }
    }
    return found;
}

extern "C" {
extern u8 DAT_003e19f8;
extern int DAT_003f39a8;
extern int DAT_003abe8c, DAT_003abe90, DAT_003abe94, DAT_003abe98, DAT_003abe9c;
extern int DAT_003abea0, DAT_003abea4, DAT_003abea8, DAT_003abeac;
u16 FUN_002bd6ec(int *, int *);
}

static inline bool IsOnlineMatch()
{
    return DAT_003e19f8 != 0 && DAT_003e1e30 != 0 && DAT_003f39a8 == 0x44 && !DAT_003eaaf0.unk06;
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
    hits += FUN_001c9f10(stats->unk18);
    all += FUN_001c9f18(stats->unk1c, stats->unk20, stats->unk24);
    SetRatio(rate, hits, all);
}

static inline void ReturnRate(float *rate, int all, int hits, const Stats *stats)
{
    hits += FUN_001c9e38(stats->unk28);
    all += FUN_001c9e40(stats->unk38, stats->unk3c, stats->unk40);
    SetRatio(rate, hits, all);
}

/* The same for a stored 16-bit number. */
static inline int ClampShort(short v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

/* Fills the player's record of an online match from the save data and the match that has just ended. */
extern "C" void FUN_002bd7ec(int *done)
{
    if (IsOnlineMatch()) {
        int index = FUN_00089f84(DAT_003e19f0)->index;
        MatchRecord *record = &PeerOf(index)->record;
        Save *save = DAT_003ea8e8;
        History *history = &save->history;
        Slot *slot = &DAT_003eaaf0.slot[index];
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
        if (DAT_003eaaf0.won)
            record->matches = Clamp(record->matches + 1, DAT_003abe8c, DAT_003abe90);
        record->wins = Clamp(history->wins + 1, DAT_003abe94, DAT_003abe98);
        FUN_000149a8(record->comment, history->comment);
        int others[4] = {0};
        int count = GetOthers(others);
        record->opponents = history->opponents;
        for (int i = 0; i < count; i++) {
            const Id *id = &DAT_003eaaf0.slot[others[i]].user.id;
            const Key *key = &DAT_003eaaf0.slot[others[i]].user.key;
            if (FindOpponent(key, id) < 0)
                record->opponents++;
        }
        int matches = Min(history->matchCount, DAT_003abe9c);
        record->good = 0;
        record->bad = 0;
        for (int i = 0; i < matches; i++)
            CountRank(record, history->match[i].rank);
        CountRank(record, FUN_001fd6d4(prize));
        const Stats *stats = &StatsOf(prize->stats, index);
        ServeRate(&record->serveRate, history->serves, history->serveHits, stats);
        ReturnRate(&record->returnRate, history->returns, history->returnHits, stats);
        int row, col;
        u16 best = FUN_002bd6ec(&record->row, &record->col);
        row = (short)ClampShort(slot->chara, DAT_003abea0, DAT_003abea4);
        col = (short)ClampShort(slot->costume, DAT_003abea8, DAT_003abeac);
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
