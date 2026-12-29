/* HSTMATCH module=hstp_trans_main.prx start=0x00166ff4 end=0x00167c40 symbol=FUN_00166ff4 lang=c++ helpers=FUN_001665c8@0x001665c8-0x001665f4 */
/* Reconstruction by an AI agent: port of load_message_choose_0015aa1c.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; the empty variadic print function FUN_001665c8 is defined static in front (its known register use decides the registers around the call) and placed by helpers=; names and types await human review. */
/* Chooses the hint that is shown while the game loads (the texts call it "Loadmes Calc"): collects the hints whose
   conditions fit in three lists (forced, not seen yet, seen), then takes the heaviest forced one or draws one. */
#include "hst/player_setup.h"
#define LookedUpdate FUN_00169698
#define HintGet FUN_00169290
#define HasItem FUN_0023ba3c
#define StringCompare FUN_00014934
#define SortPairs FUN_0001cbf0
#define DebugPrint FUN_001665c8
#define PROFILE DAT_003eb004
#define OPTIONS DAT_003eaaf0
#define NEXT_SCENE DAT_003f39a8
#define IN_MATCH DAT_003e19f8
#define MATCH DAT_003e1e04
#define LOOKED DAT_003ea34c
#define HINT_NUMBERS DAT_003e9b4c
#define NAME_NPC_000 DAT_00385680
#define NAME_NPC_001 DAT_0038568c
#define NAME_NPC_002 DAT_00385698
#define NAME_NPC_055 DAT_003856a4
#define NAME_NPC_111 DAT_003856b0
#define TEXT_LINE DAT_003856bc
#define TEXT_START DAT_003856c0
#define TEXT_FORCED_COUNT DAT_003856e8
#define TEXT_NEW_COUNT DAT_00385708
#define TEXT_LOOKED_COUNT DAT_00385728
#define TEXT_FROM_FORCED DAT_00385748
#define TEXT_FORCED_LIST DAT_00385764
#define TEXT_ITEM DAT_00385778
#define TEXT_LIST_END DAT_0038577c
#define TEXT_FROM_NEW DAT_00385780
#define TEXT_NEW_LIST DAT_00385798
#define TEXT_FROM_LOOKED DAT_003857a8
#define TEXT_LOOKED_LIST DAT_003857c0
#define TEXT_RESULT DAT_003857d0
#define TEXT_END DAT_003857e8

enum {
    MAX_HINTS = 256, HINT_COUNT = 208, ANY = -1, ITEM_KIND = 4, ITEM_GROUPS = 8, SCENE_STORY = 42, SCENE_SHOP = 49,
    SCENE_MATCH = 68
};

/* Conditions of a hint, one bit each. */
enum {
    NEED_TEN_MATCHES = 0x1, NEED_LEVEL_1 = 0x2, NEED_LEVEL_2 = 0x4, NEED_LEVEL_3 = 0x8, NEED_LEVEL_4 = 0x10,
    NEED_LEVEL_5 = 0x20, NEED_LEVEL_6 = 0x40, NEED_LEVEL_7 = 0x80, NEED_ITEM = 0x100, NEED_RACKET = 0x200,
    NEED_NPC_000 = 0x400, NEED_NPC_001 = 0x800, NEED_NPC_002 = 0x1000, NEED_NPC_055 = 0x2000, NEED_NPC_111 = 0x4000
};

struct Hint {
    signed char kind;       /* 0x00: negative: never, positive: forced until it was seen */
    int weight;             /* 0x04 */
    int lookedWeight;       /* 0x08 */
    int after;              /* 0x0c: hint that must have been seen before */
    signed char forNormal;  /* 0x10 */
    signed char forStory;   /* 0x11 */
    signed char scenes[3];  /* 0x12 */
    char pad15[0x17 - 0x15];
    signed char court;      /* 0x17 */
    int unk18;              /* 0x18 */
    int needs;              /* 0x1c */
};

struct Profile {
    char pad0000[0x1380];
    int matches;            /* 0x1380 */
};

struct Options {
    unsigned char mode;     /* 0x000 */
    char pad001[0x14 - 1];
    signed char court;      /* 0x014 */
    char pad015[0x7f - 0x15];
    unsigned char level;    /* 0x07f */
    char pad080[0x147 - 0x80];
    char opponent[0x498 - 0x147]; /* 0x147 */
    signed char unk498;     /* 0x498 */
};

struct Match {
    char pad000[0x198];
    int player;             /* 0x198 */
};

struct Pair {
    int key;
    int number;
    Pair() {}
    void Set(int newKey, int newNumber)
    {
        key = newKey;
        number = newNumber;
    }
};

struct Random {
    unsigned state;

    unsigned Next()
    {
        state = state * 0x343fd + 0x269ec3;
        return (state >> 16) & 0x7fff;
    }
    int Below(int n) { return (int)Next() % n; }
};

struct LoadMessages {
    char pad00[0xc];
    Random random;          /* 0x0c */
};

extern "C" {
void LookedUpdate(LoadMessages *);
Hint *HintGet(LoadMessages *, int index);
int HasItem(int kind, int item, void *);
int StringCompare(const char *, const char *);
void SortPairs(Pair *, int low, int high);
static void DebugPrint(...) { }
extern Profile *PROFILE;
extern Options OPTIONS;
extern int NEXT_SCENE;
extern bool IN_MATCH;
extern Match *MATCH;
extern signed char LOOKED[];
extern int HINT_NUMBERS[];
extern const char NAME_NPC_000[], NAME_NPC_001[], NAME_NPC_002[], NAME_NPC_055[], NAME_NPC_111[];
extern const char TEXT_LINE[], TEXT_START[], TEXT_FORCED_COUNT[], TEXT_NEW_COUNT[], TEXT_LOOKED_COUNT[];
extern const char TEXT_FROM_FORCED[], TEXT_FORCED_LIST[], TEXT_ITEM[], TEXT_LIST_END[], TEXT_FROM_NEW[];
extern const char TEXT_NEW_LIST[], TEXT_FROM_LOOKED[], TEXT_LOOKED_LIST[], TEXT_RESULT[], TEXT_END[];
}

inline void MemoryClear(void *memory, unsigned size)
{
    char *p = (char *)memory;
    unsigned count = size;
    if (p != 0) {
        do {
            *p++ = 0;
        } while (--count != 0);
    }
}

inline int IsLooked(int index) { return (signed char)LOOKED[index]; }

inline int CurrentPlayer()
{
    if (!IN_MATCH || MATCH == 0)
        return 0;
    return MATCH->player;
}

extern "C" int FUN_00166ff4(LoadMessages *self)
{
    int forced[MAX_HINTS];
    int forcedWeights[MAX_HINTS];
    int fresh[MAX_HINTS];
    int freshWeights[MAX_HINTS];
    int looked[MAX_HINTS];
    int lookedWeights[MAX_HINTS];
    Pair pairs[MAX_HINTS];
    int index;
    int i;
    int forcedCount, freshCount, lookedCount;
    int met;

    MemoryClear(forced, sizeof(forced));
    MemoryClear(forcedWeights, sizeof(forcedWeights));
    forcedCount = 0;
    MemoryClear(fresh, sizeof(fresh));
    MemoryClear(freshWeights, sizeof(freshWeights));
    freshCount = 0;
    MemoryClear(looked, sizeof(looked));
    MemoryClear(lookedWeights, sizeof(lookedWeights));
    lookedCount = 0;
    LookedUpdate(self);

    Options *options = &OPTIONS;
    int matches = PROFILE->matches;
    int isStory = OPTIONS.mode == 1;
    signed char scene;
    switch (NEXT_SCENE) {
    case SCENE_STORY:
        scene = 0;
        break;
    case SCENE_SHOP:
        scene = 1;
        break;
    case SCENE_MATCH:
        scene = 2;
        break;
    }
    signed char court = options->court;
    int level = options->level;
    signed char unk498 = options->unk498;
    met = 0;
    if (level > 0)
        met |= NEED_LEVEL_1;
    if (level >= 2)
        met |= NEED_LEVEL_2;
    if (level >= 3)
        met |= NEED_LEVEL_3;
    if (level >= 4)
        met |= NEED_LEVEL_4;
    if (level >= 5)
        met |= NEED_LEVEL_5;
    if (level >= 6)
        met |= NEED_LEVEL_6;
    if (level >= 7)
        met |= NEED_LEVEL_7;
    if (((PlayerSetup *)&OPTIONS)[CurrentPlayer()].unk22 / 10 == 50)
        met |= NEED_RACKET;
    if (matches >= 10)
        met |= NEED_TEN_MATCHES;
    for (i = 1; i <= ITEM_GROUPS; i++) {
        if (HasItem(ITEM_KIND, i * 10, 0) || HasItem(ITEM_KIND, i * 10 + 1, 0)) {
            met |= NEED_ITEM;
            break;
        }
    }
    const char *opponent = OPTIONS.opponent;
    if (StringCompare(opponent, NAME_NPC_000) == 0)
        met |= NEED_NPC_000;
    else if (StringCompare(opponent, NAME_NPC_001) == 0)
        met |= NEED_NPC_001;
    else if (StringCompare(opponent, NAME_NPC_002) == 0)
        met |= NEED_NPC_002;
    else if (StringCompare(opponent, NAME_NPC_055) == 0)
        met |= NEED_NPC_055;
    else if (StringCompare(opponent, NAME_NPC_111) == 0)
        met |= NEED_NPC_111;

    for (index = 0; index < HINT_COUNT; index++) {
        Hint *hint = HintGet(self, index);
        if (hint != 0 && hint->kind >= 0 && (hint->after == ANY || LOOKED[hint->after])
            && (isStory ? hint->forStory : hint->forNormal) && hint->scenes[scene] == 1
            && (hint->unk18 == ANY || hint->unk18 == unk498) && (hint->court == ANY || hint->court == court)
            && (hint->needs == ANY || (hint->needs & met)) && (LOOKED[index] ? hint->lookedWeight : hint->weight) > 0) {
            if (hint->kind > 0 && !IsLooked(index)) {
                forced[forcedCount] = index;
                forcedWeights[forcedCount] = LOOKED[index] ? hint->lookedWeight : hint->weight;
                forcedCount++;
            } else if (!IsLooked(index)) {
                fresh[freshCount] = index;
                freshWeights[freshCount] = LOOKED[index] ? hint->lookedWeight : hint->weight;
                freshCount++;
            } else {
                looked[lookedCount] = index;
                lookedWeights[lookedCount] = LOOKED[index] ? hint->lookedWeight : hint->weight;
                lookedCount++;
            }
        }
    }
    DebugPrint(TEXT_LINE);
    DebugPrint(TEXT_START);
    DebugPrint(TEXT_FORCED_COUNT, forcedCount);
    DebugPrint(TEXT_NEW_COUNT, freshCount);
    DebugPrint(TEXT_LOOKED_COUNT, lookedCount);
    DebugPrint(TEXT_LINE);
    int result;
    if (forcedCount > 0) {
        int best = 0;
        DebugPrint(TEXT_FROM_FORCED);
        DebugPrint(TEXT_FORCED_LIST);
        for (i = 0; i < forcedCount; i++) {
            if (forcedWeights[best] < forcedWeights[i])
                best = i;
            pairs[i].Set(HINT_NUMBERS[forced[i]], HINT_NUMBERS[forced[i]]);
        }
        SortPairs(pairs, 0, forcedCount - 1);
        for (i = 0; i < forcedCount; i++)
            DebugPrint(TEXT_ITEM, pairs[i].number);
        DebugPrint(TEXT_LIST_END);
        DebugPrint(TEXT_LINE);
        result = forced[best];
    } else if (freshCount > 0) {
        int total = 0;
        DebugPrint(TEXT_FROM_NEW);
        DebugPrint(TEXT_NEW_LIST);
        for (i = 0; i < freshCount; i++) {
            total += freshWeights[i];
            pairs[i].Set(HINT_NUMBERS[fresh[i]], HINT_NUMBERS[fresh[i]]);
        }
        SortPairs(pairs, 0, freshCount - 1);
        for (i = 0; i < freshCount; i++)
            DebugPrint(TEXT_ITEM, pairs[i].number);
        DebugPrint(TEXT_LIST_END);
        DebugPrint(TEXT_LINE);
        int left = self->random.Below(total);
        for (i = 0; i < freshCount - 1; i++) {
            if (left < freshWeights[i])
                break;
            left -= freshWeights[i];
        }
        result = fresh[i];
    } else {
        int total = 0;
        DebugPrint(TEXT_FROM_LOOKED);
        DebugPrint(TEXT_LOOKED_LIST);
        for (i = 0; i < lookedCount; i++) {
            total += lookedWeights[i];
            pairs[i].Set(HINT_NUMBERS[looked[i]], HINT_NUMBERS[looked[i]]);
        }
        SortPairs(pairs, 0, lookedCount - 1);
        for (i = 0; i < lookedCount; i++)
            DebugPrint(TEXT_ITEM, pairs[i].number);
        DebugPrint(TEXT_LIST_END);
        DebugPrint(TEXT_LINE);
        int left = self->random.Below(total);
        for (i = 0; i < lookedCount - 1; i++) {
            if (left < lookedWeights[i])
                break;
            left -= lookedWeights[i];
        }
        result = looked[i];
    }
    DebugPrint(TEXT_RESULT, HINT_NUMBERS[result]);
    DebugPrint(TEXT_END);
    DebugPrint(TEXT_LINE);
    return result;
}
