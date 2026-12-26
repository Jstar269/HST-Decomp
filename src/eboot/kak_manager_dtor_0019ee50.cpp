/* HSTMATCH module=EBOOT.BIN start=0x0019ee50 end=0x001a0148 symbol=__dt__10KakManagerFv lang=c++ rodata=0x002c2e18 data=0x002e1bbc helpers=FUN_0019ee24@0x0019ee24-0x0019ee50 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the slot is indexed with the int in FillPeer/FillNpc and with the enum copy in FillFirstPeer/FillFirstNpc, which are otherwise the same. */
/* Leaves the confirmation screen: when the match starts, hands the chosen characters and rules to the match work area;
   otherwise goes back to the scene before it. Then frees the models and the lists. */
#include "hst/kak_manager.h"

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
};

/* Match of the other console. */
struct PeerMatch {
    char pad0000[0x10];
    int court;              /* 0x0010 */
    char pad0014[0x1be4 - 0x14];
    int unk1be4;            /* 0x1be4 */
    char pad1be8[0x203c - 0x1be8];
    int unk203c;            /* 0x203c */
};

struct Root {
    char pad00[0x40];
    PeerMatch *match;       /* 0x40 */
};

/* Model of one player on the screen, with the character it shows. */
struct KakModel {
    char pad00[0x54];
    int chara;              /* 0x54 */
    int parts[4];           /* 0x58 */
    int racket;             /* 0x68 */
};

struct KakModels {
    virtual ~KakModels();
    KakModel **models;      /* 0x04 */
    int Chara(int i) const { return models[i]->chara; }
    int Part(int i, int part) const { return models[i]->parts[part]; }
    int Racket(int i) const { return models[i]->racket; }
};

struct ItemRow {
    unsigned char unk00;
    unsigned char cell;
    short unk02;
    float level;            /* 0x04 */
};

struct ItemDb {
    char pad0000[0x1038];
    unsigned short unk1038;
};

/* Rules of the next match. */
struct MatchRules {
    ItemDb *items;
    char pad04[0x20 - 4];
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int sets;               /* 0x30 */
    int games;              /* 0x34 */
    int unk38;
    int unk3c;
};

struct MatchPlayer {
    char pad000[0x120];
};

/* Match work area. */
struct MatchWork {
    char pad000[0x14];
    unsigned char unk14;
    char pad15[3];
    MatchPlayer players[KAK_SLOTS]; /* 0x018 */
    unsigned char judge;    /* 0x498 */
    unsigned char unk499;
    unsigned char unk49a;
    KakMatch match;         /* 0x49c */
};

struct ChoiceSettings {
    char pad0000[0x1025];
    unsigned char hand[15]; /* 0x1025 */
};

enum { CHARA_COUNT = 15 };
enum { KAK_BACK = 1, KAK_CANCEL = 2 };

extern "C" {
extern int DAT_0034a678;            /* scene that is starting */
extern NetGame *DAT_00338ac4;
extern Root *DAT_003386c8;
extern unsigned char DAT_003386b8;
extern KakManager *DAT_00341784;
extern MatchWork DAT_003417b8;
extern MatchRules DAT_00341ccc;
extern int DAT_0031101c;
extern void *DAT_0034a77c;
extern char DAT_0034179c[];
extern char DAT_0030ab9c[];
extern const char DAT_002e1b80[];   /* "Hand=%d\n" */
extern const char DAT_002e1b8c[];   /* "Racket=%d\n" */
extern const char DAT_002e1b98[];   /* "Aityaku=%d\n" */
extern const char DAT_002e1ba4[];   /* "Geta=%d\n" */
extern const char DAT_002e1bb0[];   /* "Param=%s\n" */

static void FUN_0019ee24(...)
{
}

void FUN_001fe0f4(int);
void FUN_001a0bb0(KakManager *);
int FUN_0016b534(void);
int FUN_001a4824(KakManager *, int);
void FUN_0016ba08(int);
int FUN_0016b540(void);
void FUN_0016ba78(int);
int FUN_002af920(int);
void FUN_002afa48(int *, float *, int);
CharaRec *FUN_00193474(int);
PeerRecord *FUN_001feec4(void);
int FUN_001baecc(KakModels *, int);
int FUN_001baef8(KakModels *, int);
int FUN_001baf24(KakModels *, int);
int FUN_0016bb98(int, const char *);
void FUN_001c1c50(int, const char *, int, int, int, int, int, int, int, int, int, int, int, int, int, const char *,
                  int, int, int, int, int, int, int, int, CharaRec *);
ItemRow *FUN_0016b21c(int);
void FUN_001c16b0(int, int, ItemRow *, int, int, int);
ChoiceSettings *FUN_0016bb88(void);
const char *FUN_001feac4(int, int);
int FUN_0016bb5c(void);
int FUN_0024dd40(void *, float);
int FUN_0016b550(void);
void FUN_001bb6b0(MatchWork *, int, int, int, int, int, int, int, int, int);
void FUN_001c19e4(int, int, int, bool, int);
void FUN_001c1d0c(int, int, int, int, int);
void FUN_000bcd8c(NetGame *);
void FUN_000bcf88(NetGame *);
void FUN_000bd7a4(NetGame *, const int *, int);
void FUN_00281064(PeerMatch *);
void FUN_000bb034(NetGame *, int, int);
void FUN_001ff5a4(void);
void FUN_002a4938(void);
void FUN_001baf40(KakModels *, int);
void FUN_00204394(void);
void FUN_001b2e18(void *);
void FUN_001c15bc(MatchRules *);
void *FUN_0001cbfc(void);
int FUN_0001cc54(void);
void FUN_0001bfb4(void *, void *, int);
void FUN_000104e0(void *);
void FUN_001fed58(void);
void FUN_001943b4(void);
}

static inline int GetHand(int id)
{
    ChoiceSettings *settings = FUN_0016bb88();
    if (id >= 0 && id < CHARA_COUNT)
        return settings->hand[id];
    return 1;
}

/* Who stands in a slot of the screen. */
enum KakPlace { PLACE_PLAYER1, PLACE_PLAYER2, PLACE_NPC1, PLACE_NPC2 };

/* Puts the character the other console chose into a player of the match. */
static inline void FillPeer(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakModels *models = self->models;
    CharaRec *rec = self->slots[index].rec;
    int id = models->Chara(place);
    CharaRec *row = FUN_00193474(id);
    PeerRecord *peer = FUN_001feec4();
    FUN_001c1c50(player, peer->name, id, self->models->Part(place, 0), self->models->Part(place, 1),
                 self->models->Part(place, 2), self->models->Part(place, 3), self->models->Racket(place),
                 FUN_001baecc(self->models, index), FUN_001baef8(self->models, index),
                 FUN_001baf24(self->models, index), peer->level, rec->b64, FUN_0016bb98(id, row->s68), id, row->s68,
                 rec->b66, 0, 0, rec->b67, 0, self->unk318[0], 0, 0, row);
}

/* Puts the character the other console chose into the first player of the match. */
static inline void FillFirstPeer(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakModels *models = self->models;
    CharaRec *rec = self->slots[place].rec;
    int id = models->Chara(place);
    CharaRec *row = FUN_00193474(id);
    PeerRecord *peer = FUN_001feec4();
    FUN_001c1c50(player, peer->name, id, self->models->Part(place, 0), self->models->Part(place, 1),
                 self->models->Part(place, 2), self->models->Part(place, 3), self->models->Racket(place),
                 FUN_001baecc(self->models, index), FUN_001baef8(self->models, index),
                 FUN_001baf24(self->models, index), peer->level, rec->b64, FUN_0016bb98(id, row->s68), id, row->s68,
                 rec->b66, 0, 0, rec->b67, 0, self->unk318[0], 0, 0, row);
}

/* Puts the partner of the first player into the match. */
static inline void FillPartner(KakManager *self, int player, int index, const int &level)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[index];
    CharaRec *rec = slot->rec;
    int id = self->models->Chara(place);
    CharaRec *row = FUN_00193474(id);
    int playable = slot->playable;
    int part0 = self->models->Part(place, 0);
    int part1 = self->models->Part(place, 1);
    int part2 = self->models->Part(place, 2);
    int part3 = self->models->Part(place, 3);
    int racket = self->models->Racket(place);
    int hand = GetHand(id);
    FUN_001c1c50(player, FUN_001feac4(rec->b0e, (unsigned short)id), id, part0, part1, part2, part3, racket,
                 FUN_001baecc(self->models, index), FUN_001baef8(self->models, index),
                 FUN_001baf24(self->models, index), level, FUN_0016bb5c(), FUN_0016bb98(id, row->s68), id, row->s68,
                 hand, 0, 0, FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(id)->level), playable, self->unk318[0], 0, 0, row);
}

/* Puts a character of the match table into the match. */
static inline void FillNpc(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[index];
    CharaRec *rec = slot->rec;
    FUN_0019ee24(DAT_002e1b80, rec->b7c);
    FUN_0019ee24(DAT_002e1b8c, rec->a00[5]);
    FUN_0019ee24(DAT_002e1b98, (unsigned char)rec->s7d[self->costume * 3 + 1]);
    FUN_0019ee24(DAT_002e1ba4, (unsigned char)rec->s7d[self->costume * 3 + 2]);
    FUN_0019ee24(DAT_002e1bb0, rec->s68);
    FUN_001c1c50(player, FUN_001feac4(rec->b0e, rec->h20), self->models->Chara(place), self->models->Part(place, 0),
                 self->models->Part(place, 1), self->models->Part(place, 2), self->models->Part(place, 3), rec->a00[5],
                 FUN_001baecc(self->models, index), FUN_001baef8(self->models, index),
                 FUN_001baf24(self->models, index), (unsigned char)rec->s7d[self->costume * 3 + 2],
                 (unsigned char)rec->s7d[self->costume * 3], FUN_0016bb98(rec->a00[0], rec->s68), rec->h78, rec->s68,
                 rec->b7c, 0, 0, (unsigned char)rec->s7d[self->costume * 3 + 1], slot->playable, self->unk318[1], 0,
                 slot->unk0a, rec);
}

/* Puts the first character of the match table into the match. */
static inline void FillFirstNpc(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[place];
    CharaRec *rec = slot->rec;
    FUN_0019ee24(DAT_002e1b80, rec->b7c);
    FUN_0019ee24(DAT_002e1b8c, rec->a00[5]);
    FUN_0019ee24(DAT_002e1b98, (unsigned char)rec->s7d[self->costume * 3 + 1]);
    FUN_0019ee24(DAT_002e1ba4, (unsigned char)rec->s7d[self->costume * 3 + 2]);
    FUN_0019ee24(DAT_002e1bb0, rec->s68);
    FUN_001c1c50(player, FUN_001feac4(rec->b0e, rec->h20), self->models->Chara(place), self->models->Part(place, 0),
                 self->models->Part(place, 1), self->models->Part(place, 2), self->models->Part(place, 3), rec->a00[5],
                 FUN_001baecc(self->models, index), FUN_001baef8(self->models, index),
                 FUN_001baf24(self->models, index), (unsigned char)rec->s7d[self->costume * 3 + 2],
                 (unsigned char)rec->s7d[self->costume * 3], FUN_0016bb98(rec->a00[0], rec->s68), rec->h78, rec->s68,
                 rec->b7c, 0, 0, (unsigned char)rec->s7d[self->costume * 3 + 1], slot->playable, self->unk318[1], 0,
                 slot->unk0a, rec);
}

/* Position in a list of pointers. */
struct ItemIt {
    void **p;
    ItemIt(void **at) : p(at) {}
    ItemIt &operator++() { ++p; return *this; }
    void *&operator*() const { return *p; }
};
inline bool operator==(const ItemIt &a, const ItemIt &b) { return a.p == b.p; }
inline bool operator!=(const ItemIt &a, const ItemIt &b) { return !(a == b); }

/* Tag of the library's allocator. */
struct Alloc {};

template <class List> inline void Shrink(List &list, int n, Alloc) { list.count -= n; }

/* Frees the elements of a list and empties it. */
template <class List> inline void DeleteAll(List &list)
{
    for (ItemIt it((void **)list.data); it != ItemIt((void **)list.data + list.count); ++it) {
        if (*it != 0) {
            operator delete(*it);
            *it = 0;
        }
    }
    int n = list.count;
    Shrink(list, n, Alloc());
}

KakManager::~KakManager()
{
    FUN_001fe0f4(0);
    MatchWork *work = &DAT_003417b8;
    MatchRules *rules = &DAT_00341ccc;
    switch (result) {
    case 1: {
        FUN_001a0bb0(this);
        if (FUN_001a4824(this, FUN_0016b534())) {
            if (!online || host)
                FUN_0016ba08(FUN_0016b534());
        }
        if (!online || host)
            FUN_0016ba78(FUN_0016b540());
        work->match = match;
        int exp = FUN_002af920(0);
        int level = 0;
        FUN_002afa48(&level, 0, exp);
        switch (match.kind) {
        case 2:
        case 1:
        case 5:
            if (online) {
                if (DAT_00338ac4->host)
                    FillPeer(this, 2, PLACE_PLAYER2);
                else
                    FUN_001c16b0(2, getChara(), FUN_0016b21c(getChara()), rules->unk38, level, 1);
            } else {
                FillPartner(this, 2, PLACE_PLAYER2, level);
            }
            break;
        }
        switch (match.kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            FillFirstNpc(this, 1, PLACE_NPC1);
            break;
        }
        switch (match.kind) {
        case 3:
        case 1:
        case 5:
            FillNpc(this, 3, PLACE_NPC2);
            break;
        }
        if (online && !DAT_00338ac4->host) {
            FillFirstPeer(this, 0, PLACE_PLAYER1);
            work->unk14 = rules->items->unk1038;
            FUN_0019ee24("Judge=%d\n", FUN_0016b534());
            int unk499 = FUN_0016b550();
            work->judge = FUN_0016b534();
            work->unk499 = unk499;
            work->unk49a = 0;
            FUN_001bb6b0(work, rules->unk20, rules->sets, rules->games, rules->unk2c,
                         rules->unk24, rules->unk28, rules->unk38, rules->unk3c, 1);
        } else if (online) {
            FUN_0019ee24("Judge=%d\n", FUN_0016b534());
            int id = getChara();
            int judge = FUN_0016b534();
            FUN_001c19e4(id, level, judge, FUN_0016b550() != 0, 1);
        } else {
            int id = getChara();
            int judge = FUN_0016b534();
            FUN_001c19e4(id, level, judge, FUN_0016b550() != 0, 0);
        }
        if (online) {
            PeerMatch *peer = DAT_003386c8->match;
            FUN_001c1d0c(peer->court, peer->unk1be4, peer->unk203c, peer->court + 1, peer->court + 2);
        } else {
            int court = DAT_0031101c;
            FUN_001c1d0c(court, court + 1, court + 2, court + 3, court + 4);
        }
        if (online) {
            if (DAT_00338ac4->host)
                FUN_000bcd8c(DAT_00338ac4);
            else
                FUN_000bcf88(DAT_00338ac4);
            int players[KAK_SLOTS] = { 0, 2, 1, 3 };
            FUN_000bd7a4(DAT_00338ac4, players, KAK_SLOTS);
            FUN_00281064(DAT_003386c8->match);
            DAT_003386b8 = 1;
            FUN_000bb034(DAT_00338ac4, 0, 0);
        }
        break;
    }
    case 4:
        FUN_001ff5a4();
        FUN_002a4938();
        break;
    case 2:
        FUN_001a0bb0(this);
        break;
    case 3:
        switch (DAT_0034a678) {
        case 37:
        case 38:
        case 39:
        case 40:
        case 44:
        case 45:
        case 46:
        case 47:
        case 55:
        case 56:
        case 57:
        case 58:
            FUN_001a0bb0(this);
            break;
        default:
            FUN_002a4938();
            break;
        }
        break;
    }
    DeleteAll(prizes);
    DeleteAll(courts);
    if (handicap1 || handicap2)
        FUN_001baf40(models, 1);
    else if (result == 1)
        FUN_001baf40(models, 1);
    if (models != 0) {
        delete models;
        models = 0;
    }
    FUN_00204394();
    FUN_001b2e18(DAT_0034179c);
    switch (result) {
    case 2:
        break;
    default:
        FUN_001c15bc(&DAT_00341ccc);
        break;
    }
    if (heap != 0) {
        void *region = FUN_0001cbfc();
        FUN_0001bfb4(DAT_0030ab9c, region, FUN_0001cc54());
        if (heap != 0) {
            FUN_000104e0(heap);
            heap = 0;
        }
    }
    DAT_00341784 = 0;
    FUN_001fed58();
    if (DAT_0034a678 != 41) {
        if (DAT_0034a678 == 48)
            FUN_001943b4();
    }
}
