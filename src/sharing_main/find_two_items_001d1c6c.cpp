/* HSTMATCH module=hstp_trans_main.prx start=0x001d1c6c end=0x001d1d84 symbol=FUN_001d1c6c lang=c++ */
/* Clone of src/eboot/find_two_items_001c38e0.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct MatchBase_001d1c6c {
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

struct MatchPrefix_001d1c6c {
    char pad[0xe0];
};

struct MatchItem_001d1c6c : MatchPrefix_001d1c6c, MatchBase_001d1c6c {
};

struct MatchInfo_001d1c6c {
    char pad[0x36];
    short f36;
    short pad2;
    short f3a;
};

extern "C" MatchInfo_001d1c6c *FUN_0019f928(void *);

struct MatchContainer_001d1c6c {
    char pad[0x40];
    MatchBase_001d1c6c **first;
    int count;
};

struct MatchOwner_001d1c6c {
    char pad[0x18];
    MatchContainer_001d1c6c *container;
};

struct MatchTag_001d1c6c {};

struct MatchIter_001d1c6c {
    MatchBase_001d1c6c **p;
    MatchIter_001d1c6c(MatchBase_001d1c6c **q) : p(q) {}
    MatchIter_001d1c6c &operator++() { ++p; return *this; }
    MatchBase_001d1c6c *operator*() const { return *p; }
};

extern "C" bool FUN_001d1c6c(MatchOwner_001d1c6c *self, void *key, MatchItem_001d1c6c *&first, MatchItem_001d1c6c *&second, MatchTag_001d1c6c)
{
    MatchBase_001d1c6c *item;
    MatchInfo_001d1c6c *info;
    MatchBase_001d1c6c **last;

    info = FUN_0019f928(key);
    if (info == 0) {
        return false;
    }

    first = 0;
    second = 0;

    MatchIter_001d1c6c it(self->container->first);
    last = it.p + self->container->count;

    for (; (it.p == last) ^ 1; ++it) {
        item = *it;
        if (item->getType() == 3) {
            if (info->f36 == item->id) {
                first = static_cast<MatchItem_001d1c6c *>(item);
            }
            if (info->f3a == item->id) {
                second = static_cast<MatchItem_001d1c6c *>(item);
            }
        }
    }

    return first != 0;
}
