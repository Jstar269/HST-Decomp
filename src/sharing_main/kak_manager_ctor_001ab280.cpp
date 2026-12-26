/* HSTMATCH module=hstp_trans_main.prx start=0x001ab280 end=0x001ac3f0 symbol=__ct__10KakManagerFPC8KakMatchUciiP8CharaRecP8CharaRec lang=c++ data=0x0038941c */
/* Reconstruction by an AI agent: port of kak_manager_ctor_0019dd0c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* The confirmation screen of a match: works out from the running mode what the player may change, fills the slots of the
   players and their partners and sets every list row to its start. */
#define HST_SHARING_MAIN
#define HST_SHARING_MAIN
#include "hst/kak_manager.h"

struct Tag {};

/* Running game: the settings of the other console's match. */
struct NetGame {
    char pad000[0x178];
    unsigned char host;     /* 0x178 */
};

/* Record that the two consoles exchange. */
struct PeerRecord {
    char pad000[0xe0];
    signed char level;      /* 0x0e0 */
    char pad0e1[0x10c - 0xe1];
    char name[0x450 - 0x10c]; /* 0x10c */
    int costume;            /* 0x450 */
};

struct RuleRecord {
    char pad000[0x36d];
    unsigned char handicap1; /* 0x36d */
    char pad36e[0x461 - 0x36e];
    unsigned char handicap2; /* 0x461 */
};

struct Root {
    char pad00[0x40];
    RuleRecord *rules;      /* 0x40 */
};

struct CourtScore {
    char pad000[0x138];
    int costume;            /* 0x138 */
};

/* Row of the character table. */
struct CharaRow {
    char pad00[0xc];
    unsigned char unk0c;
    unsigned char unk0d;
};

struct ChoiceSettings {
    char pad0000[0x1025];
    unsigned char hand[15]; /* 0x1025 */
};

enum { SCENE_CHALLENGE = 41, SCENE_TUTORIAL = 48 };
enum { CHARA_COUNT = 15, CHARA_NONE = 0x7fff, CHARA_KEEP = 0x7ffe, KIND_NPC = 3 };

extern "C" {
extern const char DAT_003893a0[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003893d4[];   /* "kak_manager.cpp" */
extern int DAT_003f39a8;            /* scene that is starting */
extern int DAT_003f39ac;            /* scene before it */
extern int DAT_003f39b0;            /* scene before that */
extern NetGame *DAT_003e1e04;
extern Root *DAT_003e1a08;
extern KakManager *DAT_003eaac0;
extern unsigned char DAT_003eb0b7;
extern unsigned char DAT_003eb0b8;
extern int DAT_003f468c[];

unsigned char FUN_0020dd24(void);
int FUN_002bf370(int);
void FUN_002bf498(int *, float *, int);
void FUN_001aabec(const char *, ...);
void FUN_00177750(int);
void FUN_001777c0(int);
int FUN_001772dc(void);
int FUN_001772fc(void);
unsigned char FUN_0025e52c(void);
unsigned char FUN_0025e538(void);
CourtScore *FUN_0023ce60(void);
PeerRecord *FUN_0020d694(void);
void *FUN_00000bcc(unsigned);
KakModels *FUN_001c7ac8(void *);
void FUN_001b3298(KakSlotList *, unsigned, const KakSlot &, Tag);
int FUN_001773a0(int);
unsigned short *FUN_0017759c(int, int);
CharaRow *FUN_0019fc84(int);
int FUN_00177360(int);
int FUN_00177d20(void);
ChoiceSettings *FUN_00177d4c(void);
int FUN_00177328(void);
int FUN_0020dda0(int, int);
void FUN_0017788c(int);
void FUN_001ab158(KakSlot *, int, int, int, int, int, int, int, int, int, const char *);
int FUN_0017724c(int);
int FUN_0017729c(int);
void FUN_0001ef34(void *, KakManager *);
}

static inline KakModels *NewModels(void)
{
    void *p = FUN_00000bcc(28);
    if (p != 0)
        p = FUN_001c7ac8(p);
    return (KakModels *)p;
}

static inline void FillSlot(KakSlot *slot, bool used, CharaRec *rec, int level, bool playable, bool side, unsigned char unk0a)
{
    slot->used = used;
    slot->rec = rec;
    slot->level = level;
    slot->playable = playable;
    slot->side = side;
    slot->unk0a = unk0a;
}

static inline int GetHand(int id)
{
    ChoiceSettings *settings = FUN_00177d4c();
    if (id >= 0 && id < CHARA_COUNT)
        return settings->hand[id];
    return 1;
}

/* Fills the record of the player with the character the settings name. */
static inline void FillPlayer(KakManager *self, CharaRec *rec)
{
    int id = self->getChara();
    unsigned short *colours = FUN_0017759c(id, FUN_001773a0(id));
    CharaRow *row = FUN_0019fc84(id);
    rec->b0e = KIND_NPC;
    rec->a00[0] = self->getChara();
    rec->a00[1] = colours[0];
    rec->a00[2] = colours[1];
    rec->a00[3] = colours[2];
    rec->a00[4] = colours[3];
    rec->a00[5] = FUN_00177360(id);
    rec->b0c = row->unk0c;
    rec->b0d = row->unk0d;
    rec->s7d[self->costume * 3] = FUN_00177d20();
    rec->b7c = GetHand(id);
}

/* Puts a character the settings know into a slot. */
static inline void SetSlot(KakManager *self, int index, int id, const char *name)
{
    unsigned short *colours = FUN_0017759c(id, FUN_001773a0(id));
    KakSlot *slot = &self->slots[index];
    FUN_001ab158(slot, id, colours[0], colours[1], colours[2], colours[3], FUN_00177360(id), FUN_00177d20(), GetHand(id), self->costume,
                 name);
}

static inline bool IsRemote(int index)
{
    if (index == 1) {
        if (DAT_003e1e04->host)
            return false;
        return true;
    } else {
        if (DAT_003e1e04->host)
            return true;
        return false;
    }
}

KakManager::KakManager(const KakMatch *row, unsigned char table, int, int, CharaRec *pNpc1, CharaRec *pNpc2)
{
    DAT_003eaac0 = this;
    heap = 0;
    mode = 0;
    result = 0;
    state = 1;
    next = 0;
    frames = 0;
    costume = 1;
    online = 0;
    host = 0;
    switch (DAT_003f39a8) {
    case SCENE_CHALLENGE:
    case SCENE_TUTORIAL:
        online = FUN_0020dd24();
        if (DAT_003e1e04 != 0)
            host = DAT_003e1e04->host;
        break;
    }
    ready = 0;
    int exp = FUN_002bf370(0);
    int index = 0;
    FUN_002bf498(&index, 0, exp);
    level = index;
    FUN_001aabec("Exp=%d, Level=%d\n", exp, index);
    switch (DAT_003f39a8) {
    case SCENE_CHALLENGE:
        if (online) {
            if (DAT_003e1e04->host) {
                setChara = FUN_00177750;
                getChara = FUN_001772dc;
            } else {
                setChara = FUN_001777c0;
                getChara = FUN_001772fc;
            }
        } else {
            setChara = FUN_00177750;
            getChara = FUN_001772dc;
        }
        break;
    case SCENE_TUTORIAL:
        setChara = FUN_001777c0;
        getChara = FUN_001772fc;
        break;
    default:
        setChara = FUN_001777c0;
        getChara = FUN_001772fc;
        break;
    }
    unk4c = 0;
    unk4d = 0;
    switch (DAT_003f39a8) {
    case SCENE_CHALLENGE:
        unk4c = DAT_003eb0b7;
        unk4d = DAT_003eb0b8;
        break;
    }
    unk4e = 0;
    unk4f = 0;
    unk54 = 0;
    if (DAT_003f39a8 == SCENE_CHALLENGE)
        unk4f = 1;
    for (int i = 0; i < KAK_SLOTS; i++)
        unk5c[i] = 0;
    for (int i = 0; i < KAK_SLOTS; i++)
        if (DAT_003f468c[i])
            unk5c[i] = 1;
    returning = 0;
    switch (DAT_003f39ac) {
    case 39:
    case 40:
    case 46:
    case 47:
    case 56:
    case 58:
        returning = 1;
        break;
    }
    switch (DAT_003f39a8) {
    case SCENE_CHALLENGE:
        if ((DAT_003f39ac == 37 && DAT_003f39b0 == DAT_003f39a8)
            || (DAT_003f39ac == 38 && DAT_003f39b0 == DAT_003f39a8))
            returning = 1;
        break;
    case SCENE_TUTORIAL:
        if ((DAT_003f39ac == 44 && DAT_003f39b0 == DAT_003f39a8)
            || (DAT_003f39ac == 45 && DAT_003f39b0 == DAT_003f39a8))
            returning = 1;
        break;
    }
    unk58 = 0;
    switch (DAT_003f39a8) {
    case SCENE_TUTORIAL:
        unk58 = 1;
        break;
    }
    handicap1 = 0;
    handicap2 = 0;
    switch (DAT_003f39a8) {
    case SCENE_TUTORIAL:
        if (online) {
            if (host) {
                handicap1 = FUN_0025e52c();
                handicap2 = FUN_0025e538();
            } else {
                RuleRecord *rules = DAT_003e1a08->rules;
                handicap1 = rules->handicap1 != 0;
                handicap2 = rules->handicap2 != 0;
            }
        } else {
            handicap1 = FUN_0025e52c();
            handicap2 = FUN_0025e538();
        }
        break;
    }
    switch (DAT_003f39a8) {
    case SCENE_TUTORIAL:
        costume = 3;
        break;
    case SCENE_CHALLENGE: {
        int chosen = FUN_0023ce60()->costume;
        if (online && !host)
            chosen = FUN_0020d694()->costume;
        switch (chosen) {
        case 0:
            costume = 0;
            break;
        case 2:
            costume = 2;
            break;
        default:
            costume = 1;
            break;
        }
        break;
    }
    default:
        costume = 1;
        break;
    }
    models = NewModels();
    heldLeft = 0;
    heldRight = 0;
    heldUp = 0;
    heldDown = 0;
    unke4 = 0;
    unke8 = 0;
    unk5b = 0;
    endCount = 0;
    timeoutCount = 0;
    peerWaits = 0;
    unk3a0 = 0;
    altView = 0;
    unk480 = -1;
    fromTable = table;
    match = *row;
    FUN_001b3298(&slots, KAK_SLOTS, KakSlot(), Tag());
    int first = online && !DAT_003e1e04->host ? FUN_0020d694()->level : level;
    FillSlot(&slots[0], true, &rec1, first, false, false, 0);
    bool used = false;
    bool playable = false;
    bool side = false;
    int second = 0;
    switch (match.kind) {
    case 1:
    case 5:
    case 2:
        used = true;
        if (!online)
            playable = true;
        side = true;
        if (online && DAT_003e1e04->host)
            second = FUN_0020d694()->level;
        else
            second = level;
        break;
    }
    FillSlot(&slots[1], used, &rec2, second, playable, side, 0);
    if (!pNpc1) {
        FUN_001aabec(DAT_003893a0, "pNpc1", DAT_003893d4, 1210);
        for (;;) {
        }
    }
    FillSlot(&slots[2], true, pNpc1, (unsigned char)pNpc1->s7d[costume * 3 + 2], true, false, handicap1);
    pNpc1->a00[5] = pNpc1->h7a;
    FUN_001aabec("Hand=%d\n", pNpc1->b7c);
    FUN_001aabec("Racket=%d\n", pNpc1->a00[5]);
    FUN_001aabec("Aityaku=%d\n", (unsigned char)pNpc1->s7d[costume * 3 + 1]);
    FUN_001aabec("Geta=%d\n", (unsigned char)pNpc1->s7d[costume * 3 + 2]);
    FUN_001aabec("Param=%s\n", pNpc1->s68);
    switch (match.kind) {
    case 1:
    case 5:
    case 3:
        if (!pNpc2) {
            FUN_001aabec(DAT_003893a0, "pNpc2", DAT_003893d4, 1234);
            for (;;) {
            }
        }
        FillSlot(&slots[3], true, pNpc2, (unsigned char)pNpc2->s7d[costume * 3 + 2], true, false, handicap2);
        pNpc2->a00[5] = pNpc2->h7a;
        FUN_001aabec("Hand=%d\n", pNpc2->b7c);
        FUN_001aabec("Racket=%d\n", pNpc2->a00[5]);
        FUN_001aabec("Aityaku=%d\n", (unsigned char)pNpc2->s7d[costume * 3 + 1]);
        FUN_001aabec("Geta=%d\n", (unsigned char)pNpc2->s7d[costume * 3 + 2]);
        FUN_001aabec("Param=%s\n", pNpc2->s68);
        break;
    }
    if (online && !DAT_003e1e04->host)
        FillPlayer(this, &rec2);
    else
        FillPlayer(this, &rec1);
    int partner = FUN_00177328();
    if (!online || DAT_003e1e04->host) {
        if (partner == CHARA_NONE) {
            const char *name = 0;
            partner = FUN_0020dda0(0, getChara());
            if (!online)
                FUN_0017788c(partner);
            else
                name = FUN_0020d694()->name;
            SetSlot(this, 1, partner, name);
        } else if (partner != CHARA_KEEP && (!online || DAT_003e1e04->host)) {
            FUN_0017788c(FUN_0020dda0(partner, getChara()));
            partner = FUN_00177328();
            SetSlot(this, 1, partner, 0);
        }
    }
    for (int i = 0; i < KAK_SLOTS; i++) {
        KakSlot *slot = &slots[i];
        if (slot->playable) {
            if (slot->side) {
                unk3a4[i] = 2;
                unk3b4[i] = slot->rec;
            } else {
                switch (slot->rec->b0e) {
                case 1:
                    unk3a4[i] = 1;
                    unk3b4[i] = &slot->rec->h20;
                    break;
                case 2:
                case 3:
                    unk3a4[i] = 2;
                    unk3b4[i] = slot->rec;
                    break;
                }
            }
        } else if (DAT_003eaac0->online) {
            if (IsRemote(i)) {
                unk3a4[i] = 0;
                unk3b4[i] = 0;
            } else {
                unk3a4[i] = 3;
                unk3b4[i] = 0;
                FUN_0020d694();
            }
        } else {
            unk3a4[i] = 0;
            unk3b4[i] = 0;
        }
    }
    unk2bc = 0;
    unk2c0 = 0;
    prizeRow = 0;
    unk2c8 = 0;
    unk2cc = 0;
    unk2d0 = 0;
    unk2d4 = 0;
    prizeListed = 1;
    unk2dc = 0;
    unk2e0 = 0;
    unk2e4 = FUN_0017724c(match.unk29);
    unk2e8 = 0;
    unk2ec = FUN_0017729c(match.unk2a);
    unk2f0 = 0;
    unk2f4 = match.unk2b;
    unk2f8 = 0;
    unk2fc = 0;
    courtRow = 0;
    unk304 = 0;
    unk308 = 0;
    unk30c = 0;
    unk310 = 0;
    unk314 = 0;
    unk318[0] = 0;
    unk318[1] = 0;
    unk328 = 0;
    unk32c = 0;
    modelPending = 0;
    FUN_0001ef34(DAT_003e1a08, this);
}
