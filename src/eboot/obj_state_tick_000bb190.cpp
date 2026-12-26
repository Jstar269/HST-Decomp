/* HSTMATCH module=EBOOT.BIN start=0x000bb190 end=0x000bb468 symbol=FUN_000bb190 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, revising the typed lane draft; exact match verified; names and types await human review. */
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
extern "C" void FUN_000be8a8(PendingStorage *, int);

struct PendingStorage {
    PendingItem **data;
    int count;
    ~PendingStorage() { FUN_000be8a8(this, 0); }
};

struct PendingList : PendingStorage {
    bool empty() const { return count == 0; }
    PendingIter begin() { return PendingIter(data); }
    PendingIter end() { return PendingIter(data + count); }
};

extern "C" {
    extern AdhocNet *DAT_00338ac4;
    extern char DAT_002d512c[];
    extern char DAT_002d515c[];
    extern char DAT_002d5190[];
    extern char DAT_002d5030[];
    extern char DAT_002d505c[];

    void FUN_000bd014(AdhocNet *);
    unsigned char FUN_000bda40(AdhocNet *, char *, unsigned short, int, int);
    void FUN_000bbe00(AdhocNet *);
    void FUN_000bdac4(AdhocNet *);
    void FUN_000bc800(AdhocNet *);
    void FUN_000bdb1c(AdhocNet *);
    void FUN_000ba3ac(const char *, ...);
    int FUN_002b7db0(int);
    int FUN_002b7df8(int);
    int FUN_002b7d68();
}

/* The service header still declares this pointer-sized slot as an integer. */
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
        net->unk17c = FUN_000bda40(DAT_00338ac4, DAT_00338ac4->unk38,
                                   (unsigned short)net->config.unk0c, ADHOC_MAX_PAYLOAD, 0);
        break;
    case 10:
        break;
    }
}

/* Service one ad-hoc update, including matching shutdown and the periodic update. */
extern "C" void FUN_000bb190(AdhocNet *self)
{
    const unsigned checkInterval = 90;
    if (!self->unk278) return;
    FUN_000bd014(self);
    PendingList *list = Pending(self);
    if (list) {
        PendingIter it = list->begin();
        while (it != Pending(self)->end()) {
            int &ticks = (*it)->ticks;
            if (ticks > 0) {
                --ticks;
                /* An item that just reached zero is visited once more. */
                if ((*it)->ticks > 0) ++it;
            } else {
                ++it;
            }
        }
        if (Pending(self)->empty()) {
            ReleasePending(self);
            /* The update also clears the slot after the guarded release. */
            self->unk50 = 0;
        }
    }
    switch (self->state) {
    case 4:
        if (self->unk178) FUN_000bbe00(self);
        break;
    case 9:
        if (self->unk178 && self->unk190 == 1) {
            self->unk190 = 0;
            if (-1 < self->matchingId) {
                int status = FUN_002b7db0(self->matchingId);
                if (status < 0) {
                    FUN_000ba3ac(DAT_002d512c, status);
                } else {
                    status = FUN_002b7df8(self->matchingId);
                    if (status < 0) {
                        FUN_000ba3ac(DAT_002d515c, status);
                    } else {
                        FUN_000ba3ac(DAT_002d5190);
                        self->matchingId = -1;
                    }
                }
            }
            FUN_000bdac4(self);
            self->unk17c = -1;
            self->unk168 = 1;
            int disconnect = FUN_002b7d68();
            if (disconnect < 0) {
                FUN_000ba3ac(DAT_002d5030, disconnect);
            } else {
                FUN_000ba3ac(DAT_002d505c);
                SetState(self, 3);
            }
        }
        break;
    case 11:
        break;
    }
    if (-1 < self->unk17c && self->state < 9 && self->unk178 && self->unk274 % checkInterval == 0) {
        FUN_000bc800(self);
    }
    FUN_000bdb1c(self);
    self->unk274 += 1u;
}
