/* HSTMATCH module=hstp_trans_main.prx start=0x0008c934 end=0x0008cda4 symbol=FUN_0008c934 lang=c++ rodata=0x002ce81c */
/* Reconstruction by an AI agent: port of lobby_scene_step_0008b244.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of the ad-hoc lobby scene: follows the state of the network object, starts matching as host or guest and
   sends the invitation or the answer that the pad selects; shuts the network down when its close timer ends. */
#include "hst/adhoc_address.h"
#include "hst/adhoc_net.h"
#include "hst/member_session.h"
#include "hst/pad_state.h"

struct AdhocVirtual {
    virtual ~AdhocVirtual();
};


struct FoundPeer {
    int unk00;
    AdhocAddress address;   /* 0x04 */
};
template <class T> struct PtrIter {
    T **p;
    PtrIter(T **q) : p(q) {}
    PtrIter(const PtrIter &o) : p(o.p) {}
    PtrIter &operator+=(int n)
    {
        p += n;
        return *this;
    }
    PtrIter operator+(int n) const { return PtrIter(*this) += n; }
    T *&operator*() const { return *p; }
};
template <class T> struct PtrVec {
    T **data;
    unsigned size;
    PtrIter<T> begin() { return PtrIter<T>(data); }
};

struct LobbyScene {
    char pad00[0x3c];
    AdhocAddress address;   /* 0x3c */
    int choice;             /* 0x44 */
    int ticks;              /* 0x48 */
    int netState;           /* 0x4c */
    int closeTimer;         /* 0x50 */
};

extern "C" {
extern AdhocNet *DAT_003e1e04;
extern int DAT_003e1e08;
extern PadState *DAT_003751d4;
extern int DAT_0037851c;      /* lowest choice */
extern int DAT_003f39a8;

int FUN_000bdad0(AdhocNet *);
void FUN_000bd848(AdhocNet *);
void FUN_00047cd0(void);
int FUN_000bde80(AdhocNet *);
int FUN_000bdf54(AdhocNet *, int host, int maxPeers, int dataLen, const void *data);
int FUN_000be288(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
int FUN_000bea90(AdhocNet *, const void *key);
void FUN_000c012c(AdhocNet *);
unsigned char FUN_000c0ea8(AdhocNet *, int member);
void FUN_000c02d8(AdhocNet *);
void FUN_00244258(int *, int);
void FUN_000be5d8(AdhocNet *);
}

inline PtrVec<const AdhocAddress> *Requests(AdhocNet *net) { return (PtrVec<const AdhocAddress> *)net->unk54; }
inline PtrVec<FoundPeer> *Peers(AdhocNet *net) { return (PtrVec<FoundPeer> *)net->unk50; }

inline unsigned Min(unsigned a, unsigned b)
{
    return a < b ? a : b;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : Min(hi, v);
}

extern "C" void FUN_0008c934(LobbyScene *self)
{
    if (DAT_003e1e04 == 0)
        return;
    int state = DAT_003e1e04->state;
    if (state != self->netState) {
        self->ticks = 0;
        self->netState = state;
    }
    if (self->closeTimer > 0) {
        if (--self->closeTimer <= 0) {
            FUN_000bdad0(DAT_003e1e04);
            FUN_000bd848(DAT_003e1e04);
            if (DAT_003e1e04)
                delete (AdhocVirtual *)DAT_003e1e04;
            DAT_003e1e04 = 0;
            FUN_00047cd0();
        }
        return;
    }
    if (DAT_003e1e08 != 0 && self->closeTimer <= 0) {
        self->closeTimer = 120;
        return;
    }
    switch (state) {
    case 0:
        FUN_000bde80(DAT_003e1e04);
        break;
    case 2:
        if (DAT_003751d4->byte89.st0 == 0)
            self->choice = (self->choice + 3) % 2;
        if (DAT_003751d4->byte89.st2 == 0)
            self->choice = (self->choice + 1) % 2;
        if (DAT_003751d4->byte8b.st1 == 0) {
            switch (self->choice) {
            case 0: {
                AdhocNet *net = DAT_003e1e04;
                self->address = *(AdhocAddress *)net->unk38;
                FUN_000bdf54(net, 1, 4, 6, &self->address);
                break;
            }
            case 1:
                FUN_000bdf54(DAT_003e1e04, 0, 4, 6, 0);
                break;
            }
            self->choice = 0;
        }
        break;
    case 4: {
        PtrVec<const AdhocAddress> *requests = Requests(DAT_003e1e04);
        if (requests && requests->size != 0) {
            const AdhocAddress **first = requests->data;
            FUN_000be288(DAT_003e1e04, *first, 0, 0);
            FUN_000bea90(DAT_003e1e04, *first);
        }
        if (DAT_003751d4->byte88.st3 == 0)
            FUN_000c012c(DAT_003e1e04);
        if (FUN_000c0ea8(DAT_003e1e04, -1) && DAT_003e1e04->unk190 > 1)
            FUN_000c02d8(DAT_003e1e04);
        break;
    }
    case 5: {
        PtrVec<FoundPeer> *peers = Peers(DAT_003e1e04);
        if (peers) {
            if (DAT_003751d4->byte89.st0 == 0)
                self->choice = (self->choice + peers->size + 1) % peers->size;
            if (DAT_003751d4->byte89.st2 == 0)
                self->choice = (self->choice + peers->size - 1) % peers->size;
            self->choice = Clamp(self->choice, DAT_0037851c, peers->size);
            if (DAT_003751d4->byte8b.st1 == 0)
                FUN_000be288(DAT_003e1e04, &(*(peers->begin() + self->choice))->address, 0, 0);
        }
        break;
    }
    case 8:
        if (DAT_003751d4->byte88.st3 == 0)
            FUN_000c012c(DAT_003e1e04);
        break;
    case 11:
        FUN_00244258(&DAT_003f39a8, 68);
        break;
    case 1:
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
        break;
    }
    self->ticks++;
    if (DAT_003e1e04)
        FUN_000be5d8(DAT_003e1e04);
}
