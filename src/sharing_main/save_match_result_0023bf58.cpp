/* HSTMATCH module=hstp_trans_main.prx start=0x0023bf58 end=0x0023c2b4 symbol=FUN_0023bf58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/input_counters_update_0022c4d8.cpp); exact match verified; names and types await human review. */
/* Record the result of a lobby match in the save data: best rank and score, winning or losing streak, how often each
   character was met, and the connection flags. */
struct Profile {
    short parts[6];           /* 0x00 */
};

enum { kPlaying = 1, kUnk2 = 2 };

struct SaveFile {
    char pad00000[0xd4d0];
    int streak;               /* 0xd4d0 */
    int unkd4d4;
    int unkd4d8;              /* 0xd4d8 */
    int unkd4dc;              /* 0xd4dc */
    int unkd4e0;              /* 0xd4e0 */
    short disconnects;        /* 0xd4e4 */
    short unseen[15];         /* 0xd4e6 */
    unsigned short flags;     /* 0xd504 */
    char padd506[0xe044 - 0xd506];
    int bestRank;             /* 0xe044 */
    int bestScore;            /* 0xe048 */
    char unke04c;
    bool played;              /* 0xe04d */
    bool unke04e;             /* 0xe04e */
};

struct Lobby {
    char pad000[0x138];
    int unk138;               /* 0x138 */
};

extern "C" {
extern SaveFile *DAT_003ea8e8;
extern unsigned char DAT_003eab04;
extern Profile DAT_003eab08;
extern signed char DAT_003eaf88;
extern signed char DAT_003eb0b5;
extern int DAT_0039b28c;
Lobby *FUN_0023ce60(void);
}

template <class T> static inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
static inline int Clamp(int v, const int & lo, int hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

#define STEP(won) ((won) ? 1 : -1)

static inline void Count(int &streak, bool won)
{
    if (streak > 0)
        streak = STEP(won) > 0 ? streak + STEP(won) : STEP(won);
    else if (streak < 0)
        streak = STEP(won) < 0 ? streak + STEP(won) : STEP(won);
    else
        streak = STEP(won);
}

extern "C" void FUN_0023bf58(int rank, int score)
{
    DAT_003ea8e8->played = true;
    DAT_003ea8e8->bestRank = Max(rank, DAT_003ea8e8->bestRank);
    DAT_003ea8e8->bestScore = Max(score, DAT_003ea8e8->bestScore);
    bool alone = false;
    if (FUN_0023ce60() && !FUN_0023ce60()->unk138)
        alone = true;
    DAT_003ea8e8->unke04e = alone;
    bool won = false;
    if (rank >= 3 && rank < 6)
        won = true;
    Count(DAT_003ea8e8->streak, won);
    DAT_003ea8e8->unkd4d8 = DAT_003eab04;
    DAT_003ea8e8->unkd4dc = DAT_003eaf88;
    int character = DAT_003eb0b5;
    if (character >= 0 && character < 15)
        DAT_003ea8e8->unseen[character] /= 2;
    for (int i = 0; i < 15; i++) {
        DAT_003ea8e8->unseen[i] = Clamp(DAT_003ea8e8->unseen[i] + 1, DAT_0039b28c, 200);
    }
    DAT_003ea8e8->unseen[DAT_003eab08.parts[0]] = 0;
    if (DAT_003ea8e8->flags & kPlaying) {
        short &disconnects = DAT_003ea8e8->disconnects;
        disconnects = disconnects + 1;
    }
    DAT_003ea8e8->flags &= ~kPlaying;
    DAT_003ea8e8->flags &= ~kUnk2;
    DAT_003ea8e8->unkd4e0 = 0;
}
