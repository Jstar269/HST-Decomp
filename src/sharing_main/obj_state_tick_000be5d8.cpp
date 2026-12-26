/* HSTMATCH module=hstp_trans_main.prx start=0x000be5d8 end=0x000be8dc symbol=FUN_000be5d8 lang=c++ */
/* Reconstruction by an AI agent: port of obj_state_tick_000bb190.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

struct PendingItem {
    char pad00[0x10];
    int ticks;
};

struct PendingIter {
    PendingItem **slot;
    PendingIter(PendingItem **p) : slot(p) {}
    PendingItem *operator*() const { return *slot; }
    PendingIter &operator++() { ++slot; return *this; }
};

inline bool operator==(const PendingIter &a, const PendingIter &b) { return a.slot == b.slot; }
inline bool operator!=(const PendingIter &a, const PendingIter &b) { return !(a == b); }

struct PendingStorage;
extern "C" void FUN_000c1f48(PendingStorage *, int);

struct PendingStorage {
    PendingItem **data;
    int count;
    ~PendingStorage() { FUN_000c1f48(this, 0); }
};

struct PendingList : PendingStorage {
    bool empty() const { return count == 0; }
    PendingIter begin() { return PendingIter(data); }
    PendingIter end() { return PendingIter(data + count); }
};

extern "C" {
    extern AdhocNet *DAT_003e1e04;
    extern char DAT_0037ba38[];
    extern char DAT_0037ba68[];
    extern char DAT_0037ba9c[];
    extern char DAT_0037b93c[];
    extern char DAT_0037b968[];
    extern const char DAT_0037b7e4[];
    extern const char DAT_0037b810[];
    extern const char DAT_0037b818[];

    void FUN_000c053c(AdhocNet *);
    unsigned char FUN_000c0fbc(AdhocNet *, char *, unsigned short, int, int);
    void FUN_000bf274(AdhocNet *);
    void FUN_000c1040(AdhocNet *);
    void FUN_000bfc74(AdhocNet *);
    void FUN_000c1098(AdhocNet *);
    void FUN_000bd6f0(const char *, ...);
    int FUN_002c7b38(int);
    int FUN_002c7b80(int);
    int FUN_002c7af0();
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000bd6f0(DAT_0037b7e4, txt, DAT_0037b818, line); for (;;) {} } } while (0)

static inline PendingList *Pending(AdhocNet *net)
{
    return reinterpret_cast<PendingList *>(net->unk50);
}

static inline void ReleasePending(AdhocNet *net)
{
    if (Pending(net)) {
        delete Pending(net);
        net->unk50 = 0;
    }
}

static inline void SetState(AdhocNet *net, int state)
{
    net->state = state;
    switch (net->state) {
    case 4:
    case 8:
        net->unk17c = FUN_000c0fbc(DAT_003e1e04, DAT_003e1e04->unk38,
                                   (unsigned short)net->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
        break;
    case 10:
        HST_ASSERT(false, DAT_0037b810, 313);
        break;
    }
}

extern "C" void FUN_000be5d8(AdhocNet *self)
{
    const unsigned checkInterval = 90;
    if (!self->unk278) return;
    FUN_000c053c(self);
    PendingList *list = Pending(self);
    if (list) {
        PendingIter it = list->begin();
        while (it != Pending(self)->end()) {
            int &ticks = (*it)->ticks;
            if (ticks > 0) {
                --ticks;
                if ((*it)->ticks > 0) ++it;
            } else {
                ++it;
            }
        }
        if (Pending(self)->empty()) {
            ReleasePending(self);
            self->unk50 = 0;
        }
    }
    switch (self->state) {
    case 4:
        if (self->unk178) FUN_000bf274(self);
        break;
    case 9:
        if (self->unk178 && self->unk190 == 1) {
            self->unk190 = 0;
            if (-1 < self->matchingId) {
                int status = FUN_002c7b38(self->matchingId);
                if (status < 0) {
                    FUN_000bd6f0(DAT_0037ba38, status);
                } else {
                    status = FUN_002c7b80(self->matchingId);
                    if (status < 0) {
                        FUN_000bd6f0(DAT_0037ba68, status);
                    } else {
                        FUN_000bd6f0(DAT_0037ba9c);
                        self->matchingId = -1;
                    }
                }
            }
            FUN_000c1040(self);
            self->unk17c = -1;
            self->unk168 = 1;
            int disconnect = FUN_002c7af0();
            if (disconnect < 0) {
                FUN_000bd6f0(DAT_0037b93c, disconnect);
            } else {
                FUN_000bd6f0(DAT_0037b968);
                SetState(self, 3);
            }
        }
        break;
    case 11:
        break;
    }
    if (-1 < self->unk17c && self->state < 9 && self->unk178 && self->unk274 % checkInterval == 0) {
        FUN_000bfc74(self);
    }
    FUN_000c1098(self);
    self->unk274 += 1u;
}
