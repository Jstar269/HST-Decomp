/* HSTMATCH module=EBOOT.BIN start=0x00283c14 end=0x00284f04 symbol=FUN_00283c14 lang=c++ rodata=0x002caad0 data=0x002fe988 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of the room of a wireless match: leaves it when a dialog says so, reports a network error, and otherwise
   follows the state of the network object: opens or searches a room, seats the players who ask to enter, joins the
   room under the cursor and hands the records over when the match starts. */
#include "hst/adhoc_address.h"
#include "hst/adhoc_net.h"
#include "hst/adhoc_room.h"
#include "hst/member_session.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

struct Tag {};

extern "C" {
void FUN_0028658c(void *, unsigned);
void FUN_000be864(void *, const void *, Tag);
void FUN_000be8a8(void *, int);
void FUN_00116414(void *, int, Tag);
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
    ~PtrListBase() { FUN_000be8a8(this, 0); }
};
template <class T> struct PtrList : PtrListBase<T> {
    void reserve(unsigned n)
    {
        if (this->capacity < n)
            FUN_0028658c(this, n);
    }
    void push_back(T *const &item)
    {
        if (this->size < this->capacity) {
            ++this->size;
            *(this->data + this->size - 1) = item;
        } else {
            FUN_000be864(this, &item, Tag());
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
};
struct PtrStack {
    void **data;
    int size;
    void shrink(int n, Tag tag) { FUN_00116414(this, n, Tag()); }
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
enum { SCENE_41 = 41, SCENE_48 = 48 };
#define ADHOCCTL_WLAN_SWITCH_OFF 0x80410b03
#define ADHOCCTL_LEFT_CHANNEL 0x80410b0f

extern "C" {
extern AdhocNet *DAT_00338ac4;
extern int DAT_00338ac8;            /* last error of the network */
extern DialogMgr *DAT_003415ac;
extern int DAT_003415d4;
extern Game *DAT_003386c8;
extern unsigned char DAT_003386b8;
extern int DAT_0034a678;
extern Profile DAT_00341d10;
extern int DAT_002fe9ac, DAT_002fe9b0, DAT_002fe9b4;
void *FUN_00011090(void *, const void *, unsigned);
char *FUN_000149a8(char *, const char *);
void FUN_002803d8(const char *, ...);
void FUN_00103628(DialogMgr *, int);
int FUN_001155c0(DialogMgr *);
void FUN_00114168(DialogMgr *, int, const char *, int, int);
TextBank *FUN_0018c9f4(int);
bool FUN_00190724(int);
void FUN_00280404(void);
void FUN_002805fc(char *text, int ask, int message, const char *name);
int FUN_000bab10(AdhocNet *);
int FUN_000babb8(AdhocNet *, int host, int maxPeers, int dataLen, const void *data);
int FUN_000bae98(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
bool FUN_000bafd0(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
int FUN_000bb034(AdhocNet *, int dataLen, const void *data);
int FUN_000bb61c(AdhocNet *, const AdhocAddress *);
int FUN_000bbba4(AdhocNet *, const void *key);
void FUN_000bcc88(AdhocNet *);
void FUN_000bce08(AdhocNet *);
unsigned char FUN_000bd92c(AdhocNet *, int member);
void FUN_00282214(AdhocRoom *, int);
void FUN_002815c4(AdhocRoom *);
void FUN_00283660(AdhocRoom *);
void FUN_00283874(AdhocRoom *);
SeqPlayer FUN_00284f04(const PlayerEntry &);
void FUN_00285334(AdhocRoom *);
}

static inline PtrVec<Request> *Requests(AdhocNet *net) { return (PtrVec<Request> *)net->unk54; }
static inline PtrVec<FoundPeer> *Peers(AdhocNet *net) { return (PtrVec<FoundPeer> *)net->unk50; }
static inline MemberSession *Members(AdhocNet *net) { return (MemberSession *)net; }
static inline void SetGroup(AdhocNet *net, TwoWords group) { *(TwoWords *)net->unk27c = group; }

static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

static inline void CloseDialog(DialogMgr *mgr) { mgr->items.clear(); }

static inline const char *Message(int index)
{
    return TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_NET, index);
}

static inline void Close(AdhocRoom *self)
{
    self->closing = 1;
    FUN_00280404();
    DAT_003386c8->closing = 1;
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
        FUN_002803d8("ERROR: room_info.team_pattern = %d\n", self->info.teamPattern);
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
    self->info.vacancies = Clamp(self->info.vacancies, DAT_002fe9ac, DAT_002fe9b0);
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
    self->shown[i].player[0] = FUN_00284f04(self->info.entries[i]);
    self->shown[i].player[0].fromHost = 1;
}

static inline void ShowEntries(AdhocRoom *self)
{
    for (int i = 0; i < ROOM_PEERS; i++)
        ShowEntry(self, i);
}

static inline void ShowRoom(AdhocRoom *self) { ShowEntries(self); }

extern "C" void FUN_00283c14(AdhocRoom *self)
{
    if (!self->closing && FUN_001155c0(DAT_003415ac) && DAT_003415ac->mode == DIALOG_NOTICE) {
        FUN_00103628(DAT_003415ac, 1);
        CloseDialog(DAT_003415ac);
        if (self->busy) {
            Close(self);
            return;
        }
    }
    if (DAT_003386b8 || !self->ready || DAT_00338ac4 == 0 || self->closing)
        return;
    if (self->busy && (DAT_003415ac->sprites->sprite[0]->flags & 3)) {
        CloseDialog(DAT_003415ac);
        Close(self);
        return;
    }
    if ((DAT_003415d4 == 0 || FUN_00190724(DAT_003415d4)) && DAT_00338ac8 != 0 && self->noticeDelay <= 0) {
        const char *text;
        self->noticeDelay = NOTICE_FRAMES;
        switch (DAT_00338ac8) {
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
            FUN_00114168(DAT_003415ac, DIALOG_NOTICE, text, 0, 0);
            self->busy = 1;
        }
        return;
    }
    int state = DAT_00338ac4->state;
    if (state != self->netState)
        self->netState = state;
    switch (state) {
    case NET_IDLE:
        FUN_000bab10(DAT_00338ac4);
        break;
    case NET_READY:
        if (self->isHost) {
            self->info.address = *(HardwareAddress *)DAT_00338ac4->unk38;
            SetGroup(DAT_00338ac4, self->info.unk10);
            FUN_000babb8(DAT_00338ac4, 1, PlayersNeeded(self), ROOM_INFO_SIZE, &self->info);
        } else {
            FUN_000babb8(DAT_00338ac4, 0, PlayersNeeded(self), ROOM_INFO_SIZE, 0);
        }
        break;
    case NET_HOST: {
        FUN_00283660(self);
        int players = 0;
        AdhocNet *net = DAT_00338ac4;
        for (int i = 0; i < ROOM_PEERS; i++) {
            if (Members(net)->members[i].used && self->received[i].player[0].active)
                players++;
        }
        PtrVec<Request> *requests = Requests(net);
        if (requests && requests->size != 0) {
            Request *request = requests->data[0];
            if (players >= PlayersNeeded(self)) {
                FUN_000bafd0(DAT_00338ac4, &request->address, 0, 0);
            } else if (self->info.unk01) {
                if (self->joinRequests > 0) {
                    FUN_000bafd0(DAT_00338ac4, &request->address, 0, 0);
                } else {
                    FUN_00011090(&self->joining, request->data, request->size);
                    self->joining.address = *(HardwareAddress *)&request->address;
                    self->joinRequests = 1;
                }
            } else {
                FUN_000bae98(DAT_00338ac4, &request->address, SEQ_INFO_SIZE, &self->own);
            }
            FUN_000bb61c(DAT_00338ac4, &request->address);
        }
        for (int i = 0; (unsigned)i < ROOM_PEERS; i++)
            self->own.ids[i] = -1;
        for (int i = 0; i < ROOM_PEERS; i++) {
            MemberSession *members = Members(DAT_00338ac4);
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
            self->info.isHost.v[i] = peer == FUN_000bbba4(DAT_00338ac4, Members(DAT_00338ac4)->unk3e);
            Announce(&self->info.entries[i], self->shown[i].player[0]);
        }
        (Profile &)self->info.profile = DAT_00341d10;
        if (self->info.unk01 && self->joinRequests > 0) {
            FUN_000bb034(DAT_00338ac4, 0, 0);
            bool canAsk = DAT_0034a678 == SCENE_48 || DAT_0034a678 == SCENE_41;
            if (!self->busy && canAsk && !self->joining.player[0].active) {
                FUN_002805fc(self->question, 1, 0, self->joining.player[0].name);
                self->busy = 1;
            }
        } else {
            FUN_000bb034(DAT_00338ac4, ROOM_INFO_SIZE, &self->info);
        }
        if (self->leaving) {
            self->leaving = 0;
            FUN_000bcc88(DAT_00338ac4);
        }
        if (FUN_000bd92c(DAT_00338ac4, -1) && players >= PlayersNeeded(self))
            FUN_000bce08(DAT_00338ac4);
        break;
    }
    case NET_SEARCH: {
        FUN_00283660(self);
        PtrVec<FoundPeer> *peers = Peers(DAT_00338ac4);
        if (peers) {
            PtrList<FoundPeer> rooms;
            rooms.reserve(peers->size);
            for (PtrIter<FoundPeer> it = peers->begin(); it != peers->end(); ++it) {
                FoundPeer *peer = *it;
                if (peer->infoSize > 0)
                    rooms.push_back(peer);
            }
            self->found = rooms.size;
            self->cursor = Clamp(self->cursor, DAT_002fe9b4, self->found - 1);
            FoundPeer *peer = 0;
            if (self->found > 0) {
                FoundPeer **it = rooms.data;
                it += self->cursor;
                peer = *it;
                self->info = *peer->info;
                SetGroup(DAT_00338ac4, self->info.unk10);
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
                        FUN_002815c4(self);
                        break;
                    case 2:
                        self->own.player[0].seat = 2;
                        FUN_002815c4(self);
                        self->own.player[1].seat = 3;
                        break;
                    }
                } else {
                    self->own.player[0].seat = 1;
                }
                FUN_000bae98(DAT_00338ac4, &peer->address, SEQ_INFO_SIZE, &self->own);
            }
        }
        self->waited = 0;
        break;
    }
    case NET_JOINED:
        FUN_00283660(self);
        if (self->info.unk01) {
            MemberSession *members = Members(DAT_00338ac4);
            int count = 0;
            for (int i = 0; i < ROOM_PEERS; i++) {
                if (members->members[i].used)
                    count++;
            }
            if (count == 0) {
                if (self->waited >= 0 && self->waited++ > WAIT_FRAMES) {
                    self->waited = -1;
                    FUN_00282214(self, 0);
                }
            } else {
                self->waited = 0;
            }
        }
        if (self->leaving) {
            self->leaving = 0;
            FUN_000bcc88(DAT_00338ac4);
        }
        break;
    case NET_STARTED:
        if (!self->info.unk01)
            FUN_00285334(self);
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
    FUN_00283874(self);
}
