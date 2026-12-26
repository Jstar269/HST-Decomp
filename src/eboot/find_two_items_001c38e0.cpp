/* HSTMATCH module=EBOOT.BIN start=0x001c38e0 end=0x001c39f8 symbol=FUN_001c38e0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct MatchBase_001c38e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int getType();
    char pad[0x30];
    int id;
};

struct MatchPrefix_001c38e0 {
    char pad[0xe0];
};

struct MatchItem_001c38e0 : MatchPrefix_001c38e0, MatchBase_001c38e0 {
};

struct MatchInfo_001c38e0 {
    char pad[0x36];
    short f36;
    short pad2;
    short f3a;
};

extern "C" MatchInfo_001c38e0 *FUN_00193118(void *);

struct MatchContainer_001c38e0 {
    char pad[0x40];
    MatchBase_001c38e0 **first;
    int count;
};

struct MatchOwner_001c38e0 {
    char pad[0x18];
    MatchContainer_001c38e0 *container;
};

struct MatchTag_001c38e0 {};

struct MatchIter_001c38e0 {
    MatchBase_001c38e0 **p;
    MatchIter_001c38e0(MatchBase_001c38e0 **q) : p(q) {}
    MatchIter_001c38e0 &operator++() { ++p; return *this; }
    MatchBase_001c38e0 *operator*() const { return *p; }
};

extern "C" bool FUN_001c38e0(MatchOwner_001c38e0 *self, void *key, MatchItem_001c38e0 *&first, MatchItem_001c38e0 *&second, MatchTag_001c38e0)
{
    MatchBase_001c38e0 *item;
    MatchInfo_001c38e0 *info;
    MatchBase_001c38e0 **last;

    info = FUN_00193118(key);
    if (info == 0) {
        return false;
    }

    first = 0;
    second = 0;

    MatchIter_001c38e0 it(self->container->first);
    last = it.p + self->container->count;

    for (; (it.p == last) ^ 1; ++it) {
        item = *it;
        if (item->getType() == 3) {
            if (info->f36 == item->id) {
                first = static_cast<MatchItem_001c38e0 *>(item);
            }
            if (info->f3a == item->id) {
                second = static_cast<MatchItem_001c38e0 *>(item);
            }
        }
    }

    return first != 0;
}
