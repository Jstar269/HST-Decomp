/* HSTMATCH module=hstp_trans_main.prx start=0x0029513c end=0x0029650c symbol=FUN_0029513c lang=c++ rodata=0x002db090 data=0x003a7890 */
/* Reconstruction by an AI agent: port of adhoc_room_update_00283c14.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the room of a wireless match: leaves it when a dialog says so, reports a network error, and otherwise
   follows the state of the network object: opens or searches a room, seats the players who ask to enter, joins the
   room under the cursor and hands the records over when the match starts. */
#define HST_SHARING_MAIN
#define HST_TEXT_BANK_SHARING
#include "hst/adhoc_address.h"
#include "hst/adhoc_net.h"
#include "hst/adhoc_room.h"
#include "hst/member_session.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

/* Asserts of the debug build. */
#define ASSERT(c, text, line)                                                  \
    if (!(c)) {                                                                \
        FUN_002918a8(DAT_003a7734, text, DAT_003a7774, line);                  \
        for (;;)                                                               \
            ;                                                                  \
    }

struct Tag {};

extern "C" {
extern const char DAT_002d0050[];       /* "sprite.h" */
extern const char DAT_002d005c[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0090[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003a7734[];       /* the same format */
extern const char DAT_003a7774[];       /* "adhoc_matching.cpp" */
extern const char DAT_003a7804[];       /* "false" */
extern const char DAT_003a78c0[];       /* "sizeof(my_info) == peer->optlen" */
void FUN_002918a8(const char *, ...);
void FUN_00297c8c(void *, unsigned);
void FUN_000c1f04(void *, const void *, Tag);
void FUN_000c1f48(void *, int);
void FUN_00121330(void *, int, Tag);
}

/* A console found by the search. */
struct FoundPeer {
    int unk00;
    AdhocAddress address;   /* 0x04 */
    const RoomInfo *info;   /* 0x0c */
    int infoSize;           /* 0x10 */
};

/* A console that asks to enter. */
struct Request {
    AdhocAddress address;
    const void *data;       /* 0x08 */
    int size;               /* 0x0c */
};

template <class T> struct PtrIter {
    T **p;
    PtrIter(T **q) : p(q) {}
    T *&operator*() const { return *p; }
    PtrIter &operator++()
    {
        ++p;
        return *this;
    }
};
template <class T> inline bool operator==(const PtrIter<T> &a, const PtrIter<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const PtrIter<T> &a, const PtrIter<T> &b) { return !(a == b); }
template <class T> struct PtrVec {
    T **data;
    unsigned size;
    PtrIter<T> begin() const { return PtrIter<T>(data); }
    PtrIter<T> end() { return PtrIter<T>(data + size); }
};

template <class T> struct PtrListBase {
    T **data;
    unsigned size;
    unsigned capacity;
    PtrListBase() : data(0), size(0), capacity(0) {}
    ~PtrListBase() { FUN_000c1f48(this, 0); }
};
template <class T> struct PtrList : PtrListBase<T> {
    void reserve(unsigned n)
    {
        if (this->capacity < n)
            FUN_00297c8c(this, n);
    }
    void push_back(T *const &item)
    {
        if (this->size < this->capacity) {
            ++this->size;
            *(this->data + this->size - 1) = item;
        } else {
            FUN_000c1f04(this, &item, Tag());
        }
    }
};

struct SpriteFlags {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};
struct SpriteList {
    char pad00[0x10];
    SpriteFlags **sprite;   /* 0x10 */
    int spriteCount;        /* 0x14 */
    SpriteFlags *GetSprite(int sprite_index)
    {
        if (!(sprite_index >= 0 && sprite_index < spriteCount)) {
            FUN_002918a8(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
            for (;;)
                ;
        }
        return sprite[sprite_index];
    }
};
struct PtrStack {
    void **data;
    int size;
    void shrink(int n, Tag tag) { FUN_00121330(this, n, Tag()); }
    void clear() { shrink(size, Tag()); }
};
struct DialogMgr {
    char pad00[0x54];
    SpriteList *sprites;    /* 0x54 */
    char pad58[0x68 - 0x58];
    int mode;               /* 0x68 */
    char pad6c[0x8c - 0x6c];
    PtrStack items;         /* 0x8c */
};
struct Game {
    char pad00[0x44];
    unsigned char closing;  /* 0x44 */
};

enum { NET_IDLE = 0, NET_READY = 2, NET_HOST = 4, NET_SEARCH = 5, NET_JOINED = 8, NET_STARTED = 11 };
enum { TEXT_GROUP_NET = 16, DIALOG_NOTICE = 6, NOTICE_FRAMES = 120, WAIT_FRAMES = 300 };
enum { ROOM_KIND_SHARING = 2 };
enum { SCENE_41 = 41, SCENE_48 = 48 };
#define ADHOCCTL_WLAN_SWITCH_OFF 0x80410b03
#define ADHOCCTL_LEFT_CHANNEL 0x80410b0f

extern "C" {
extern AdhocNet *DAT_003e1e04;
extern int DAT_003e1e08;            /* last error of the network */
extern DialogMgr *DAT_003ea8ec;
extern int DAT_003ea914;
extern Game *DAT_003e1a08;
extern unsigned char DAT_003e19f8;
extern int DAT_003f39a8;
extern Profile DAT_003eb048;
extern int DAT_003a78b4, DAT_003a78b8, DAT_003a78bc;
void *FUN_00011090(void *, const void *, unsigned);
char *FUN_000149a8(char *, const char *);
void FUN_00108f54(DialogMgr *, int);
int FUN_001204dc(DialogMgr *);
void FUN_0011e940(DialogMgr *, int, const char *, int, int);
TextBank *FUN_001991d4(int);
bool FUN_0019cf34(int);
void FUN_002918d4(void);
void FUN_002918e4(char *text, int ask, int message, const char *name);
int FUN_000bde80(AdhocNet *);
int FUN_000bdf54(AdhocNet *, int host, int maxPeers, int dataLen, const void *data);
int FUN_000be288(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
bool FUN_000be418(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
int FUN_000be47c(AdhocNet *, int dataLen, const void *data);
int FUN_000bea90(AdhocNet *, const AdhocAddress *);
int FUN_000bf018(AdhocNet *, const void *key);
void FUN_000c012c(AdhocNet *);
void FUN_000c02d8(AdhocNet *);
unsigned char FUN_000c0ea8(AdhocNet *, int member);
void FUN_00293700(AdhocRoom *, int);
void FUN_002929dc(AdhocRoom *);
void FUN_00294b88(AdhocRoom *);
void FUN_00294d9c(AdhocRoom *);
SeqPlayer FUN_0029650c(const PlayerEntry &);
void FUN_0029693c(AdhocRoom *);
}

static inline PtrVec<Request> *Requests(AdhocNet *net) { return (PtrVec<Request> *)net->unk54; }
static inline PtrVec<FoundPeer> *Peers(AdhocNet *net) { return (PtrVec<FoundPeer> *)net->unk50; }
static inline MemberSession *Members(AdhocNet *net) { return (MemberSession *)net; }
static inline void SetGroup(AdhocNet *net, TwoWords group) { *(TwoWords *)net->unk27c = group; }

static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

static inline void CloseDialog(DialogMgr *mgr) { mgr->items.clear(); }

static inline const char *Message(int index)
{
    return TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_NET, index);
}

static inline void Close(AdhocRoom *self)
{
    self->closing = 1;
    FUN_002918d4();
    DAT_003e1a08->closing = 1;
}

/* Players that the chosen teams need. */
static inline int PlayersNeeded(const AdhocRoom *self)
{
    if (self->info.rules.value[RULE_TEAMS] == 0)
        return 2;
    switch (self->info.teamPattern) {
    case 3:
    case 2:
        return 2;
    case 1:
        return 3;
    case 0:
        return 4;
    default:
        FUN_002918a8("ERROR: room_info.team_pattern = %d\n", self->info.teamPattern);
        ASSERT(false, DAT_003a7804, 685);
        return 4;
    }
}

static inline void SetVacancies(AdhocRoom *self, int players)
{
    if (self->info.rules.value[RULE_TEAMS] == 0) {
        self->info.vacancies = 2 - players;
    } else {
        switch (self->info.teamPattern) {
        case 0:
            self->info.vacancies = 4 - players;
            break;
        case 1:
            self->info.vacancies = 3 - players;
            break;
        case 2:
            self->info.vacancies = 2 - players;
            break;
        case 3:
            self->info.vacancies = 2 - players;
            break;
        }
    }
    self->info.vacancies = Clamp(self->info.vacancies, DAT_003a78b4, DAT_003a78b8);
}

static inline void Announce(PlayerEntry *entry, const SeqPlayer &player)
{
    *(CharaData *)entry = player;
    entry->level = player.level;
    FUN_000149a8(entry->name, player.name);
    entry->unkec = player.unkfc;
    entry->unkf0 = player.unk100;
    entry->unkf1 = player.unk101;
}

/* Shows the players that the host of the room announces. */
static inline void ShowEntry(AdhocRoom *self, int i)
{
    self->shown[i].player[0] = FUN_0029650c(self->info.entries[i]);
    self->shown[i].player[0].fromHost = 1;
}

static inline void ShowEntries(AdhocRoom *self)
{
    for (int i = 0; i < ROOM_PEERS; i++)
        ShowEntry(self, i);
}

static inline void ShowRoom(AdhocRoom *self) { ShowEntries(self); }

extern "C" void FUN_0029513c(AdhocRoom *self)
{
    if (!self->closing && FUN_001204dc(DAT_003ea8ec) && DAT_003ea8ec->mode == DIALOG_NOTICE) {
        FUN_00108f54(DAT_003ea8ec, 1);
        CloseDialog(DAT_003ea8ec);
        if (self->busy) {
            Close(self);
            return;
        }
    }
    if (DAT_003e19f8 || !self->ready || DAT_003e1e04 == 0 || self->closing)
        return;
    if (self->busy && (DAT_003ea8ec->sprites->GetSprite(0)->flags & 3)) {
        CloseDialog(DAT_003ea8ec);
        Close(self);
        return;
    }
    if ((DAT_003ea914 == 0 || FUN_0019cf34(DAT_003ea914)) && DAT_003e1e08 != 0 && self->noticeDelay <= 0) {
        const char *text;
        self->noticeDelay = NOTICE_FRAMES;
        switch (DAT_003e1e08) {
        case ADHOCCTL_WLAN_SWITCH_OFF:
            text = Message(3);
            break;
        case ADHOCCTL_LEFT_CHANNEL:
            text = Message(4);
            break;
        default:
            text = Message(16);
            break;
        }
        if (text) {
            FUN_0011e940(DAT_003ea8ec, DIALOG_NOTICE, text, 0, 0);
            self->busy = 1;
        }
        return;
    }
    int state = DAT_003e1e04->state;
    if (state != self->netState)
        self->netState = state;
    switch (state) {
    case NET_IDLE:
        FUN_000bde80(DAT_003e1e04);
        break;
    case NET_READY:
        if (self->isHost) {
            AdhocNet *net = DAT_003e1e04;
            self->info.address = *(HardwareAddress *)net->unk38;
            SetGroup(net, self->info.unk10);
            FUN_000bdf54(net, 1, PlayersNeeded(self), ROOM_INFO_SIZE, &self->info);
        } else {
            FUN_000bdf54(DAT_003e1e04, 0, PlayersNeeded(self), ROOM_INFO_SIZE, 0);
        }
        break;
    case NET_HOST: {
        FUN_00294b88(self);
        int players = 0;
        AdhocNet *net = DAT_003e1e04;
        for (int i = 0; i < ROOM_PEERS; i++) {
            if (Members(net)->members[i].used && self->received[i].player[0].active)
                players++;
        }
        PtrVec<Request> *requests = Requests(net);
        if (requests && requests->size != 0) {
            Request *request = requests->data[0];
            if (players >= PlayersNeeded(self)) {
                FUN_000be418(DAT_003e1e04, &request->address, 0, 0);
            } else if (self->info.unk01) {
                if (self->joinRequests > 0) {
                    FUN_000be418(DAT_003e1e04, &request->address, 0, 0);
                } else {
                    ASSERT(sizeof(self->joining) == request->size, DAT_003a78c0, 1238);
                    FUN_00011090(&self->joining, request->data, request->size);
                    self->joining.address = *(HardwareAddress *)&request->address;
                    self->joinRequests = 1;
                }
            } else {
                FUN_000be288(DAT_003e1e04, &request->address, SEQ_INFO_SIZE, &self->own);
            }
            FUN_000bea90(DAT_003e1e04, &request->address);
        }
        for (int i = 0; (unsigned)i < ROOM_PEERS; i++)
            self->own.ids[i] = -1;
        for (int i = 0; i < ROOM_PEERS; i++) {
            MemberSession *members = Members(DAT_003e1e04);
            if (members->members[i].used && self->received[i].player[0].active) {
                if (i == members->found)
                    self->own.ids[self->own.player[0].seat] = i;
                else if (self->received[i].wantedSeat >= 0 && self->own.ids[self->received[i].wantedSeat] < 0)
                    self->own.ids[self->received[i].wantedSeat] = i;
            }
        }
        self->info.players = players;
        FUN_000149a8(self->info.title, self->own.player[0].name);
        SetVacancies(self, players);
        for (int i = 0; i < ROOM_PEERS; i++) {
            int peer = self->shown[i].player[0].peer;
            self->info.isHost.v[i] = peer == FUN_000bf018(DAT_003e1e04, Members(DAT_003e1e04)->unk3e);
            Announce(&self->info.entries[i], self->shown[i].player[0]);
        }
        (Profile &)self->info.profile = DAT_003eb048;
        if (self->info.unk01 && self->joinRequests > 0) {
            FUN_000be47c(DAT_003e1e04, 0, 0);
            bool canAsk = DAT_003f39a8 == SCENE_48 || DAT_003f39a8 == SCENE_41;
            if (!self->busy && canAsk && !self->joining.player[0].active) {
                FUN_002918e4(self->question, 1, 0, self->joining.player[0].name);
                self->busy = 1;
            }
        } else {
            FUN_000be47c(DAT_003e1e04, ROOM_INFO_SIZE, &self->info);
        }
        if (self->leaving) {
            self->leaving = 0;
            FUN_000c012c(DAT_003e1e04);
        }
        if (FUN_000c0ea8(DAT_003e1e04, -1) && players >= PlayersNeeded(self))
            FUN_000c02d8(DAT_003e1e04);
        break;
    }
    case NET_SEARCH: {
        FUN_00294b88(self);
        PtrVec<FoundPeer> *peers = Peers(DAT_003e1e04);
        if (peers) {
            PtrList<FoundPeer> rooms;
            rooms.reserve(peers->size);
            for (PtrIter<FoundPeer> it = peers->begin(); it != peers->end(); ++it) {
                FoundPeer *peer = *it;
                if (peer->info->rules.value[RULE_KIND] == ROOM_KIND_SHARING)
                    rooms.push_back(peer);
            }
            self->found = rooms.size;
            self->cursor = Clamp(self->cursor, DAT_003a78bc, self->found - 1);
            FoundPeer *peer = 0;
            if (self->found > 0) {
                FoundPeer **it = rooms.data;
                it += self->cursor;
                peer = *it;
                self->info = *peer->info;
                SetGroup(DAT_003e1e04, self->info.unk10);
                if (peer->infoSize > 0)
                    self->info.unk00 = 1;
                else
                    self->info.unk00 = 0;
                ShowRoom(self);
            }
            if (self->leaving && peer) {
                self->leaving = 0;
                if (self->info.rules.value[RULE_TEAMS] == 1) {
                    switch (self->info.teamPattern) {
                    case 3:
                        self->own.player[0].seat = 1;
                        FUN_002929dc(self);
                        break;
                    case 2:
                        self->own.player[0].seat = 2;
                        FUN_002929dc(self);
                        self->own.player[1].seat = 3;
                        break;
                    }
                } else {
                    self->own.player[0].seat = 1;
                }
                FUN_000be288(DAT_003e1e04, &peer->address, SEQ_INFO_SIZE, &self->own);
            }
        }
        self->waited = 0;
        break;
    }
    case NET_JOINED:
        FUN_00294b88(self);
        if (self->info.unk01) {
            MemberSession *members = Members(DAT_003e1e04);
            int count = 0;
            for (int i = 0; i < ROOM_PEERS; i++) {
                if (members->members[i].used)
                    count++;
            }
            if (count == 0) {
                if (self->waited >= 0 && self->waited++ > WAIT_FRAMES) {
                    self->waited = -1;
                    FUN_00293700(self, 0);
                }
            } else {
                self->waited = 0;
            }
        }
        if (self->leaving) {
            self->leaving = 0;
            FUN_000c012c(DAT_003e1e04);
        }
        break;
    case NET_STARTED:
        if (!self->info.unk01)
            FUN_0029693c(self);
        return;
    case 1:
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
        break;
    }
    self->frame++;
    FUN_00294d9c(self);
}
