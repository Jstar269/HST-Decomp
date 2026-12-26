/* HSTMATCH module=hstp_trans_main.prx start=0x001ac3f0 end=0x001ad6e8 symbol=__dt__10KakManagerFv lang=c++ rodata=0x002d3324 data=0x0038947c helpers=FUN_001aabec@0x001aabec-0x001aac18 */
/* Reconstruction by an AI agent: port of kak_manager_dtor_0019ee50.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/kak_manager_dtor_0019ee50.cpp. */
/* Leaves the confirmation screen: when the match starts, hands the chosen characters and rules to the match work area;
   otherwise goes back to the scene before it. Then frees the models and the lists. */
#define HST_SHARING_MAIN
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
extern int DAT_003f39a8;            /* scene that is starting */
extern NetGame *DAT_003e1e04;
extern Root *DAT_003e1a08;
extern unsigned char DAT_003e19f8;
extern KakManager *DAT_003eaac0;
extern MatchWork DAT_003eaaf0;
extern MatchRules DAT_003eb004;
extern int DAT_003ba31c;
extern void *DAT_003f3aac;
extern char DAT_003eaad8[];
extern char DAT_003b3e6c[];
extern const char DAT_00389438[];   /* "Hand=%d\n" */
extern const char DAT_00389444[];   /* "Racket=%d\n" */
extern const char DAT_00389450[];   /* "Aityaku=%d\n" */
extern const char DAT_0038945c[];   /* "Geta=%d\n" */
extern const char DAT_00389468[];   /* "Param=%s\n" */

static void FUN_001aabec(...)
{
}

void FUN_0020c8c4(int);
void FUN_001ae17c(KakManager *);
int FUN_001776f8(void);
int FUN_001b1df0(KakManager *, int);
void FUN_00177bcc(int);
int FUN_00177704(void);
void FUN_00177c3c(int);
int FUN_002bf370(int);
void FUN_002bf498(int *, float *, int);
CharaRec *FUN_0019fc84(int);
PeerRecord *FUN_0020d694(void);
int FUN_001c8c14(KakModels *, int);
int FUN_001c8c40(KakModels *, int);
int FUN_001c8c6c(KakModels *, int);
int FUN_00177d88(int, const char *);
void FUN_001cfe64(int, const char *, int, int, int, int, int, int, int, int, int, int, int, int, int, const char *,
                  int, int, int, int, int, int, int, int, CharaRec *);
ItemRow *FUN_001773e0(int);
void FUN_001cf8c4(int, int, ItemRow *, int, int, int);
ChoiceSettings *FUN_00177d4c(void);
const char *FUN_0020d294(int, int);
int FUN_00177d20(void);
int FUN_0025df78(void *, float);
int FUN_00177714(void);
void FUN_001c946c(MatchWork *, int, int, int, int, int, int, int, int, int);
void FUN_001cfbf8(int, int, int, bool, int);
void FUN_001cff20(int, int, int, int, int);
void FUN_000c0230(NetGame *);
void FUN_000c0484(NetGame *);
void FUN_000c0d20(NetGame *, const int *, int);
void FUN_002923dc(PeerMatch *);
void FUN_000be47c(NetGame *, int, int);
void FUN_0020dd74(void);
void FUN_002b40c8(void);
void FUN_001c8c88(KakModels *, int);
void FUN_00212bfc(void);
void FUN_001c0f48(void *);
void FUN_001cf7d0(MatchRules *);
void *FUN_0001c848(void);
int FUN_0001c8a0(void);
void FUN_0001bb2c(void *, void *, int);
void FUN_000104e0(void *);
void FUN_0020d528(void);
void FUN_001a0bc4(void);
}

static inline int GetHand(int id)
{
    ChoiceSettings *settings = FUN_00177d4c();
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
    CharaRec *row = FUN_0019fc84(id);
    PeerRecord *peer = FUN_0020d694();
    FUN_001cfe64(player, peer->name, id, self->models->Part(place, 0), self->models->Part(place, 1),
                 self->models->Part(place, 2), self->models->Part(place, 3), self->models->Racket(place),
                 FUN_001c8c14(self->models, index), FUN_001c8c40(self->models, index),
                 FUN_001c8c6c(self->models, index), peer->level, rec->b64, FUN_00177d88(id, row->s68), id, row->s68,
                 rec->b66, 0, 0, rec->b67, 0, self->unk318[0], 0, 0, row);
}

/* Puts the character the other console chose into the first player of the match. */
static inline void FillFirstPeer(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakModels *models = self->models;
    CharaRec *rec = self->slots[place].rec;
    int id = models->Chara(place);
    CharaRec *row = FUN_0019fc84(id);
    PeerRecord *peer = FUN_0020d694();
    FUN_001cfe64(player, peer->name, id, self->models->Part(place, 0), self->models->Part(place, 1),
                 self->models->Part(place, 2), self->models->Part(place, 3), self->models->Racket(place),
                 FUN_001c8c14(self->models, index), FUN_001c8c40(self->models, index),
                 FUN_001c8c6c(self->models, index), peer->level, rec->b64, FUN_00177d88(id, row->s68), id, row->s68,
                 rec->b66, 0, 0, rec->b67, 0, self->unk318[0], 0, 0, row);
}

/* Puts the partner of the first player into the match. */
static inline void FillPartner(KakManager *self, int player, int index, const int &level)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[index];
    CharaRec *rec = slot->rec;
    int id = self->models->Chara(place);
    CharaRec *row = FUN_0019fc84(id);
    int playable = slot->playable;
    int part0 = self->models->Part(place, 0);
    int part1 = self->models->Part(place, 1);
    int part2 = self->models->Part(place, 2);
    int part3 = self->models->Part(place, 3);
    int racket = self->models->Racket(place);
    int hand = GetHand(id);
    FUN_001cfe64(player, FUN_0020d294(rec->b0e, (unsigned short)id), id, part0, part1, part2, part3, racket,
                 FUN_001c8c14(self->models, index), FUN_001c8c40(self->models, index),
                 FUN_001c8c6c(self->models, index), level, FUN_00177d20(), FUN_00177d88(id, row->s68), id, row->s68,
                 hand, 0, 0, FUN_0025df78(DAT_003f3aac, FUN_001773e0(id)->level), playable, self->unk318[0], 0, 0, row);
}

/* Puts a character of the match table into the match. */
static inline void FillNpc(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[index];
    CharaRec *rec = slot->rec;
    FUN_001aabec(DAT_00389438, rec->b7c);
    FUN_001aabec(DAT_00389444, rec->a00[5]);
    FUN_001aabec(DAT_00389450, (unsigned char)rec->s7d[self->costume * 3 + 1]);
    FUN_001aabec(DAT_0038945c, (unsigned char)rec->s7d[self->costume * 3 + 2]);
    FUN_001aabec(DAT_00389468, rec->s68);
    FUN_001cfe64(player, FUN_0020d294(rec->b0e, rec->h20), self->models->Chara(place), self->models->Part(place, 0),
                 self->models->Part(place, 1), self->models->Part(place, 2), self->models->Part(place, 3), rec->a00[5],
                 FUN_001c8c14(self->models, index), FUN_001c8c40(self->models, index),
                 FUN_001c8c6c(self->models, index), (unsigned char)rec->s7d[self->costume * 3 + 2],
                 (unsigned char)rec->s7d[self->costume * 3], FUN_00177d88(rec->a00[0], rec->s68), rec->h78, rec->s68,
                 rec->b7c, 0, 0, (unsigned char)rec->s7d[self->costume * 3 + 1], slot->playable, self->unk318[1], 0,
                 slot->unk0a, rec);
}

/* Puts the first character of the match table into the match. */
static inline void FillFirstNpc(KakManager *self, int player, int index)
{
    KakPlace place = (KakPlace)index;
    KakSlot *slot = &self->slots[place];
    CharaRec *rec = slot->rec;
    FUN_001aabec(DAT_00389438, rec->b7c);
    FUN_001aabec(DAT_00389444, rec->a00[5]);
    FUN_001aabec(DAT_00389450, (unsigned char)rec->s7d[self->costume * 3 + 1]);
    FUN_001aabec(DAT_0038945c, (unsigned char)rec->s7d[self->costume * 3 + 2]);
    FUN_001aabec(DAT_00389468, rec->s68);
    FUN_001cfe64(player, FUN_0020d294(rec->b0e, rec->h20), self->models->Chara(place), self->models->Part(place, 0),
                 self->models->Part(place, 1), self->models->Part(place, 2), self->models->Part(place, 3), rec->a00[5],
                 FUN_001c8c14(self->models, index), FUN_001c8c40(self->models, index),
                 FUN_001c8c6c(self->models, index), (unsigned char)rec->s7d[self->costume * 3 + 2],
                 (unsigned char)rec->s7d[self->costume * 3], FUN_00177d88(rec->a00[0], rec->s68), rec->h78, rec->s68,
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
    FUN_0020c8c4(0);
    MatchWork *work = &DAT_003eaaf0;
    MatchRules *rules = &DAT_003eb004;
    switch (result) {
    case 1: {
        FUN_001ae17c(this);
        if (FUN_001b1df0(this, FUN_001776f8())) {
            if (!online || host)
                FUN_00177bcc(FUN_001776f8());
        }
        if (!online || host)
            FUN_00177c3c(FUN_00177704());
        work->match = match;
        int exp = FUN_002bf370(0);
        int level = 0;
        FUN_002bf498(&level, 0, exp);
        switch (match.kind) {
        case 2:
        case 1:
        case 5:
            if (online) {
                if (DAT_003e1e04->host)
                    FillPeer(this, 2, PLACE_PLAYER2);
                else
                    FUN_001cf8c4(2, getChara(), FUN_001773e0(getChara()), rules->unk38, level, 1);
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
        if (online && !DAT_003e1e04->host) {
            FillFirstPeer(this, 0, PLACE_PLAYER1);
            work->unk14 = rules->items->unk1038;
            FUN_001aabec("Judge=%d\n", FUN_001776f8());
            int unk499 = FUN_00177714();
            work->judge = FUN_001776f8();
            work->unk499 = unk499;
            work->unk49a = 0;
            FUN_001c946c(work, rules->unk20, rules->sets, rules->games, rules->unk2c,
                         rules->unk24, rules->unk28, rules->unk38, rules->unk3c, 1);
        } else if (online) {
            FUN_001aabec("Judge=%d\n", FUN_001776f8());
            int id = getChara();
            int judge = FUN_001776f8();
            FUN_001cfbf8(id, level, judge, FUN_00177714() != 0, 1);
        } else {
            int id = getChara();
            int judge = FUN_001776f8();
            FUN_001cfbf8(id, level, judge, FUN_00177714() != 0, 0);
        }
        if (online) {
            PeerMatch *peer = DAT_003e1a08->match;
            FUN_001cff20(peer->court, peer->unk1be4, peer->unk203c, peer->court + 1, peer->court + 2);
        } else {
            int court = DAT_003ba31c;
            FUN_001cff20(court, court + 1, court + 2, court + 3, court + 4);
        }
        if (online) {
            if (DAT_003e1e04->host)
                FUN_000c0230(DAT_003e1e04);
            else
                FUN_000c0484(DAT_003e1e04);
            int players[KAK_SLOTS] = { 0, 2, 1, 3 };
            FUN_000c0d20(DAT_003e1e04, players, KAK_SLOTS);
            FUN_002923dc(DAT_003e1a08->match);
            DAT_003e19f8 = 1;
            FUN_000be47c(DAT_003e1e04, 0, 0);
        }
        break;
    }
    case 4:
        FUN_0020dd74();
        FUN_002b40c8();
        break;
    case 2:
        FUN_001ae17c(this);
        break;
    case 3:
        switch (DAT_003f39a8) {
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
            FUN_001ae17c(this);
            break;
        default:
            FUN_002b40c8();
            break;
        }
        break;
    }
    DeleteAll(prizes);
    DeleteAll(courts);
    if (handicap1 || handicap2)
        FUN_001c8c88(models, 1);
    else if (result == 1)
        FUN_001c8c88(models, 1);
    if (models != 0) {
        delete models;
        models = 0;
    }
    FUN_00212bfc();
    FUN_001c0f48(DAT_003eaad8);
    switch (result) {
    case 2:
        break;
    default:
        FUN_001cf7d0(&DAT_003eb004);
        break;
    }
    if (heap != 0) {
        void *region = FUN_0001c848();
        FUN_0001bb2c(DAT_003b3e6c, region, FUN_0001c8a0());
        if (heap != 0) {
            FUN_000104e0(heap);
            heap = 0;
        }
    }
    DAT_003eaac0 = 0;
    FUN_0020d528();
    if (DAT_003f39a8 != 41) {
        if (DAT_003f39a8 == 48)
            FUN_001a0bc4();
    }
}
