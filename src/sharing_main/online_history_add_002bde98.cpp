/* HSTMATCH module=hstp_trans_main.prx start=0x002bde98 end=0x002be7c0 symbol=FUN_002bde98 lang=c++ */
/* Reconstruction by an AI agent: port of online_history_add_002ae670.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/online_history.h"

/* What the session keeps for each peer. */
struct PeerData {
    char unk0[0x140];
    MatchRecord record;
};

extern "C" {
extern const char DAT_002d9270[], DAT_002d924c[], DAT_002d9244[];
void FUN_002be7c0(const char *, ...);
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

/* Games that a side won in a set. */
static inline int GetGames(const Rules *rules, int side, int setNo)
{
    if (!(setNo < sizeof(rules->score[0]) / sizeof(rules->score[0][0]))) {
        FUN_002be7c0(DAT_002d9270, DAT_002d924c, DAT_002d9244, 138);
        for (;;) {
        }
    }
    return rules->score[side][setNo];
}

static inline MatchRecord *RecordOf(int index)
{
    return &((PeerData *)FUN_000c8538(DAT_003e1e30, index))->record;
}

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

struct RtcDate {
    u16 year, month, day, hour, minute, second;
    unsigned microsecond;
};

typedef unsigned long long RtcTick;

#define HISTORY_MAX 100

extern "C" {
extern int DAT_003abeb0, DAT_003abeb4, DAT_003abeb8, DAT_003abebc, DAT_003abec0, DAT_003abec4;
extern const char DAT_003abec8[];
void FUN_002beba0(History *, int);
void FUN_002becd8(Opponent *, int);
void FUN_002bee50(Match *, int);
int FUN_002c7aa0(RtcTick *);
int FUN_002c7a98(const RtcTick *, RtcTick *);
int FUN_002c7aa8(RtcDate *, const RtcTick *);
void FUN_002be7c0(const char *, ...);
}

static inline int ClampTop(const int &v, const int &lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline int FindOpponentOf(const User &user) { return FindOpponent(&user.key, &user.id); }

/* Adds the match that has just ended to the history: the totals, the opponents (the latest first) and the match. */
extern "C" void FUN_002bde98(void)
{
    int index = FUN_00089f84(DAT_003e19f0)->index;
    MatchRecord *record = RecordOf(index);
    History *history = &DAT_003ea8e8->history;
    Slot *slot = &DAT_003eaaf0.slot[index];
    Prize *prize = GetPrize();
    const Stats *stats = &StatsOf(prize->stats, index);
    history->matches = record->matches;
    history->wins = record->wins;
    history->opponents = record->opponents;
    history->serveHits += FUN_001c9f10(stats->unk18);
    history->serves += FUN_001c9f18(stats->unk1c, stats->unk20, stats->unk24);
    history->returnHits += FUN_001c9e38(stats->unk28);
    history->returns += FUN_001c9e40(stats->unk38, stats->unk3c, stats->unk40);
    if (record->rating > history->bestRating)
        history->bestRating = record->rating;
    int row = (short)Clamp(slot->chara, DAT_003abeb0, DAT_003abeb4);
    int col = (short)Clamp(slot->costume, DAT_003abeb8, DAT_003abebc);
    u16 &uses = history->grid[row][col];
    uses = uses < 0xffff ? uses + 1 : uses;
    history->row = record->row;
    history->col = record->col;

    int others[4] = {0};
    int count = GetOthers(others);
    int beaten[4] = {0};
    int lost[4] = {0};
    for (int i = 0; i < count; i++) {
        MatchRecord *theirs = RecordOf(others[i]);
        const Key *key = &theirs->user.key;
        int found = FindOpponent(key, &theirs->user.id);
        if (found >= 0) {
            beaten[i] = history->opponent[found].beaten;
            lost[i] = history->opponent[found].lost;
            FUN_002beba0(history, found);
        } else {
            beaten[i] = 0;
            lost[i] = 0;
        }
    }
    FUN_002becd8(history->opponent, count);
    history->opponentCount = ClampTop(history->opponentCount + count, DAT_003abec0, HISTORY_MAX);
    for (int i = 0; i < count; i++) {
        int other = others[i];
        MatchRecord *theirs = &PeerOf(other)->record;
        Slot *theirSlot = &DAT_003eaaf0.slot[other];
        int wins = beaten[i];
        int losses = lost[i];
        switch (FUN_001fd6d4(prize)) {
        case 3:
        case 4:
        case 5:
            wins++;
            break;
        default:
            losses++;
            break;
        }
        history->opponent[i].user = theirs->user;
        FUN_000149a8(history->opponent[i].name, theirSlot->name);
        history->opponent[i].rating = theirs->rating;
        history->opponent[i].matches = theirs->matches;
        history->opponent[i].wins = theirs->wins;
        FUN_000149a8(history->opponent[i].comment, theirs->comment);
        history->opponent[i].beaten = wins;
        history->opponent[i].lost = losses;
        history->opponent[i].opponents = theirs->opponents;
        history->opponent[i].good = theirs->good;
        history->opponent[i].bad = theirs->bad;
        history->opponent[i].dani = theirSlot->dani;
        history->opponent[i].serveRate = theirs->serveRate;
        history->opponent[i].returnRate = theirs->returnRate;
        history->opponent[i].row = theirs->row;
        history->opponent[i].col = theirs->col;
    }

    FUN_002bee50(history->match, 1);
    history->matchCount = ClampTop(history->matchCount + 1, DAT_003abec4, HISTORY_MAX);
    Match *match = &history->match[0];
    match->playerCount = DAT_003e1e84->singles ? 2 : 4;
    match->own = index;
    for (int i = 0; i < match->playerCount; i++) {
        MatchRecord *theirs = RecordOf(i);
        Slot *theirSlot = &DAT_003eaaf0.slot[i];
        FUN_000149a8(match->player[i].name, theirSlot->name);
        match->player[i].computer = theirSlot->computer != 0;
        match->player[i].rating = theirs->rating;
        if (theirSlot->edited == 1)
            match->player[i].chara = theirSlot->editNumber + 1000;
        else
            match->player[i].chara = theirSlot->chara;
        match->player[i].ids[0] = theirSlot->parts[0];
        match->player[i].ids[1] = theirSlot->parts[1];
        match->player[i].ids[2] = theirSlot->parts[2];
        match->player[i].ids[3] = theirSlot->parts[3];
        match->player[i].ids[4] = theirSlot->costume;
        match->player[i].unk2a = theirSlot->unk9c;
        match->player[i].unk2b = theirSlot->unk9d;
        match->player[i].unk2c = theirSlot->unk9e;
        match->player[i].hand = theirSlot->hand;
        match->player[i].aityaku = theirSlot->aityaku;
    }
    match->won = DAT_003eaaf0.won != 0;
    match->sets = DAT_003eaaf0.sets;
    match->games = DAT_003eaaf0.games;
    FUN_000114c0(match->score, 0, sizeof(match->score));
    for (int i = 0; i < match->sets; i++) {
        match->score[i][0] = GetGames(DAT_003e1e84, 0, i);
        match->score[i][1] = GetGames(DAT_003e1e84, 1, i);
    }
    match->unk10c = DAT_003eaaf0.unk03;
    match->unk110 = DAT_003eaaf0.unk09;
    match->unk114 = DAT_003eaaf0.unk0a;
    match->unk118[0] = DAT_003eaaf0.slot[0].unkcb;
    match->unk118[1] = DAT_003eaaf0.slot[1].unkcb;
    match->course = DAT_003eaaf0.course;
    match->rank = FUN_001fd6d4(prize);
    match->year = 0;
    match->month = 0;
    match->day = 0;
    RtcTick utc;
    int error = FUN_002c7aa0(&utc);
    if (error != 0) {
        FUN_002be7c0(DAT_003abec8, error);
    } else {
        RtcTick local;
        RtcDate date;
        FUN_002c7a98(&utc, &local);
        FUN_002c7aa8(&date, &local);
        match->year = date.year;
        match->month = date.month;
        match->day = date.day;
    }
}
