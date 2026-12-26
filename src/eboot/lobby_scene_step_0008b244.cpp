/* HSTMATCH module=EBOOT.BIN start=0x0008b244 end=0x0008b6b4 symbol=FUN_0008b244 lang=c++ rodata=0x002be8e4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern AdhocNet *DAT_00338ac4;
extern int DAT_00338ac8;
extern PadState *DAT_002cfc8c;
extern int DAT_002d2460;      /* lowest choice */
extern int DAT_0034a678;

int FUN_000ba78c(AdhocNet *);
void FUN_000ba504(AdhocNet *);
void FUN_0004784c(void);
int FUN_000bab10(AdhocNet *);
int FUN_000babb8(AdhocNet *, int host, int maxPeers, int dataLen, const void *data);
int FUN_000bae98(AdhocNet *, const AdhocAddress *, int dataLen, const void *data);
int FUN_000bb61c(AdhocNet *, const void *key);
void FUN_000bcc88(AdhocNet *);
unsigned char FUN_000bd92c(AdhocNet *, int member);
void FUN_000bce08(AdhocNet *);
void FUN_00234158(int *, int);
void FUN_000bb190(AdhocNet *);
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

extern "C" void FUN_0008b244(LobbyScene *self)
{
    if (DAT_00338ac4 == 0)
        return;
    int state = DAT_00338ac4->state;
    if (state != self->netState) {
        self->ticks = 0;
        self->netState = state;
    }
    if (self->closeTimer > 0) {
        if (--self->closeTimer <= 0) {
            FUN_000ba78c(DAT_00338ac4);
            FUN_000ba504(DAT_00338ac4);
            if (DAT_00338ac4)
                delete (AdhocVirtual *)DAT_00338ac4;
            DAT_00338ac4 = 0;
            FUN_0004784c();
        }
        return;
    }
    if (DAT_00338ac8 != 0 && self->closeTimer <= 0) {
        self->closeTimer = 120;
        return;
    }
    switch (state) {
    case 0:
        FUN_000bab10(DAT_00338ac4);
        break;
    case 2:
        if (DAT_002cfc8c->byte89.st0 == 0)
            self->choice = (self->choice + 3) % 2;
        if (DAT_002cfc8c->byte89.st2 == 0)
            self->choice = (self->choice + 1) % 2;
        if (DAT_002cfc8c->byte8b.st1 == 0) {
            switch (self->choice) {
            case 0: {
                AdhocNet *net = DAT_00338ac4;
                self->address = *(AdhocAddress *)net->unk38;
                FUN_000babb8(net, 1, 4, 6, &self->address);
                break;
            }
            case 1:
                FUN_000babb8(DAT_00338ac4, 0, 4, 6, 0);
                break;
            }
            self->choice = 0;
        }
        break;
    case 4: {
        PtrVec<const AdhocAddress> *requests = Requests(DAT_00338ac4);
        if (requests && requests->size != 0) {
            const AdhocAddress **first = requests->data;
            FUN_000bae98(DAT_00338ac4, *first, 0, 0);
            FUN_000bb61c(DAT_00338ac4, *first);
        }
        if (DAT_002cfc8c->byte88.st3 == 0)
            FUN_000bcc88(DAT_00338ac4);
        if (FUN_000bd92c(DAT_00338ac4, -1) && DAT_00338ac4->unk190 > 1)
            FUN_000bce08(DAT_00338ac4);
        break;
    }
    case 5: {
        PtrVec<FoundPeer> *peers = Peers(DAT_00338ac4);
        if (peers) {
            if (DAT_002cfc8c->byte89.st0 == 0)
                self->choice = (self->choice + peers->size + 1) % peers->size;
            if (DAT_002cfc8c->byte89.st2 == 0)
                self->choice = (self->choice + peers->size - 1) % peers->size;
            self->choice = Clamp(self->choice, DAT_002d2460, peers->size);
            if (DAT_002cfc8c->byte8b.st1 == 0)
                FUN_000bae98(DAT_00338ac4, &(*(peers->begin() + self->choice))->address, 0, 0);
        }
        break;
    }
    case 8:
        if (DAT_002cfc8c->byte88.st3 == 0)
            FUN_000bcc88(DAT_00338ac4);
        break;
    case 11:
        FUN_00234158(&DAT_0034a678, 68);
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
    if (DAT_00338ac4)
        FUN_000bb190(DAT_00338ac4);
}
