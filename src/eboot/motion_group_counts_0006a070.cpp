/* HSTMATCH module=EBOOT.BIN start=0x0006a070 end=0x0006a208 symbol=FUN_0006a070 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane ol2); exact match verified; names and types await human review. */
/* Counts for the chosen motion set how many steps each motion group needs, and keeps the sums in a map keyed by
   group. */
#pragma inline_depth(8)
struct Tag {};
struct Motion {
    short id0;
    short group;            /* 0x02 */
    short pad04;
    short step;             /* 0x06 */
    short length;           /* 0x08 */
    char pad0a[30];
};
struct Clock {
    char pad00[8];
    float interval;         /* 0x08 */
};
struct CountPair {
    int first;
    int second;
    CountPair(const int &a, const int &b) : first(a), second(b) {}
};
struct CountNode;
struct CountMap;
struct CountIterator {
    CountNode *node;
    CountIterator() {}
    CountIterator(const CountIterator &o) : node(o.node) {}
    CountIterator(CountNode *n) : node(n) {}
    bool operator!=(const CountIterator &o) const { return node != o.node; }
};
struct InsertResult {
    CountIterator position;
    bool inserted;
    InsertResult() {}
    InsertResult(const InsertResult &o) : position(o.position), inserted(o.inserted) {}
};
extern "C" {
CountIterator FUN_0006b0f4(CountMap *map, const int *key);
CountPair *FUN_0006b064(CountMap *map, const int *key);
void FUN_0006b888(CountMap *map);
InsertResult FUN_0006b8c8(CountMap *map, const CountPair *pair);
}
struct CountMap {
    int compare;
    CountNode *root;        /* 0x04, the end node starts here */
    int size;
    CountIterator Find(const int &key) { return FUN_0006b0f4(this, &key); }
    CountIterator End() { return CountIterator((CountNode *)&root); }
    int &operator[](const int &key) { return FUN_0006b064(this, &key)->second; }
    InsertResult Insert(const CountPair &pair) { return FUN_0006b8c8(this, &pair); }
    void Clear() { FUN_0006b888(this); }
};
struct MotionSet {
    int f00;
    Clock *clock;           /* 0x04 */
    Motion *motions;        /* 0x08 */
    int count;              /* 0x0c */
    unsigned capacity;
    CountMap uses;          /* 0x14 */
    Motion *Begin() { return motions; }
    Motion *End() { return motions + count; }
};
struct SetNode {
    char pad00[16];
    MotionSet set;          /* 0x10 */
};
struct SetIterator {
    SetNode *node;
    SetIterator(SetNode *n) : node(n) {}
    SetIterator &operator++();
    SetIterator &operator--();
    MotionSet &operator*() { return node->set; }
};
extern "C" {
void FUN_000643e8(SetIterator *it);
void FUN_0006b584(SetIterator *it);
}
inline SetIterator &SetIterator::operator++() { FUN_000643e8(this); return *this; }
inline SetIterator &SetIterator::operator--() { FUN_0006b584(this); return *this; }
struct SetList {
    char pad00[12];
    SetNode *first;         /* 0x0c */
    SetIterator Begin() { return SetIterator(first); }
    MotionSet &At(int index);
};
extern "C" SetList *DAT_00331c28;
struct MotionIterator {
    Motion *motion;
    MotionIterator(Motion *m) : motion(m) {}
    bool operator==(const MotionIterator &o) const { return motion == o.motion; }
    bool operator!=(const MotionIterator &o) const { return !(*this == o); }
    MotionIterator &operator++() { ++motion; return *this; }
    Motion *operator->() const { return motion; }
};
static inline void Advance(SetIterator &it, int n, Tag)
{
    if (n >= 0) {
        for (; n > 0; n--)
            ++it;
    } else {
        for (; n < 0; n++)
            --it;
    }
}

inline MotionSet &SetList::At(int index)
{
    SetIterator it = Begin();
    Advance(it, index, Tag());
    return *it;
}

extern "C" void FUN_0006a070(int index)
{
    MotionSet &set = DAT_00331c28->At(index);
    CountMap &counts = set.uses;
    counts.Clear();
    int interval = (int)set.clock->interval;
    for (MotionIterator it = set.Begin(); it != set.End(); ++it) {
        Motion *motion = it.motion;
        int uses = motion->length / motion->step + 1;
        uses += motion->length / interval + 1;
        if (counts.Find(motion->group) != counts.End())
            counts[motion->group] += uses;
        else
            counts.Insert(CountPair(motion->group, uses));
    }
}
