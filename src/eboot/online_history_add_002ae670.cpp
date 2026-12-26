/* HSTMATCH module=EBOOT.BIN start=0x002ae670 end=0x002aef3c symbol=FUN_002ae670 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/online_history.h"

/* What the session keeps for each peer. */
struct PeerData {
    char unk0[0x140];
    MatchRecord record;
};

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

static inline MatchRecord *RecordOf(int index)
{
    return &((PeerData *)FUN_000c4ba0(DAT_00338af0, index))->record;
}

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

struct RtcDate {
    u16 year, month, day, hour, minute, second;
    unsigned microsecond;
};

typedef unsigned long long RtcTick;

#define HISTORY_MAX 100

extern "C" {
extern int DAT_00302d98, DAT_00302d9c, DAT_00302da0, DAT_00302da4, DAT_00302da8, DAT_00302dac;
extern const char DAT_00302db0[];
void FUN_002af29c(History *, int);
void FUN_002af348(Opponent *, int);
void FUN_002af480(Match *, int);
int FUN_002b7d18(RtcTick *);
int FUN_002b7d10(const RtcTick *, RtcTick *);
int FUN_002b7d20(RtcDate *, const RtcTick *);
void FUN_002aef3c(const char *, ...);
}

static inline int ClampTop(const int &v, const int &lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline int FindOpponentOf(const User &user) { return FindOpponent(&user.key, &user.id); }

/* Adds the match that has just ended to the history: the totals, the opponents (the latest first) and the match. */
extern "C" void FUN_002ae670(void)
{
    int index = FUN_0008882c(DAT_003386b0)->index;
    MatchRecord *record = RecordOf(index);
    History *history = &DAT_003415a8->history;
    Slot *slot = &DAT_003417b8.slot[index];
    Prize *prize = GetPrize();
    const Stats *stats = &StatsOf(prize->stats, index);
    history->matches = record->matches;
    history->wins = record->wins;
    history->opponents = record->opponents;
    history->serveHits += FUN_001bc128(stats->unk18);
    history->serves += FUN_001bc130(stats->unk1c, stats->unk20, stats->unk24);
    history->returnHits += FUN_001bc050(stats->unk28);
    history->returns += FUN_001bc058(stats->unk38, stats->unk3c, stats->unk40);
    if (record->rating > history->bestRating)
        history->bestRating = record->rating;
    int row = (short)Clamp(slot->chara, DAT_00302d98, DAT_00302d9c);
    int col = (short)Clamp(slot->costume, DAT_00302da0, DAT_00302da4);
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
            FUN_002af29c(history, found);
        } else {
            beaten[i] = 0;
            lost[i] = 0;
        }
    }
    FUN_002af348(history->opponent, count);
    history->opponentCount = ClampTop(history->opponentCount + count, DAT_00302da8, HISTORY_MAX);
    for (int i = 0; i < count; i++) {
        int other = others[i];
        MatchRecord *theirs = &PeerOf(other)->record;
        Slot *theirSlot = &DAT_003417b8.slot[other];
        int wins = beaten[i];
        int losses = lost[i];
        switch (FUN_001ef2d8(prize)) {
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

    FUN_002af480(history->match, 1);
    history->matchCount = ClampTop(history->matchCount + 1, DAT_00302dac, HISTORY_MAX);
    Match *match = &history->match[0];
    match->playerCount = DAT_00338b44->singles ? 2 : 4;
    match->own = index;
    for (int i = 0; i < match->playerCount; i++) {
        MatchRecord *theirs = RecordOf(i);
        Slot *theirSlot = &DAT_003417b8.slot[i];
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
    match->won = DAT_003417b8.won != 0;
    match->sets = DAT_003417b8.sets;
    match->games = DAT_003417b8.games;
    FUN_000114c0(match->score, 0, sizeof(match->score));
    for (int i = 0; i < match->sets; i++) {
        match->score[i][0] = DAT_00338b44->score[0][i];
        match->score[i][1] = DAT_00338b44->score[1][i];
    }
    match->unk10c = DAT_003417b8.unk03;
    match->unk110 = DAT_003417b8.unk09;
    match->unk114 = DAT_003417b8.unk0a;
    match->unk118[0] = DAT_003417b8.slot[0].unkcb;
    match->unk118[1] = DAT_003417b8.slot[1].unkcb;
    match->course = DAT_003417b8.course;
    match->rank = FUN_001ef2d8(prize);
    match->year = 0;
    match->month = 0;
    match->day = 0;
    RtcTick utc;
    int error = FUN_002b7d18(&utc);
    if (error != 0) {
        FUN_002aef3c(DAT_00302db0, error);
    } else {
        RtcTick local;
        RtcDate date;
        FUN_002b7d10(&utc, &local);
        FUN_002b7d20(&date, &local);
        match->year = date.year;
        match->month = date.month;
        match->day = date.day;
    }
}
