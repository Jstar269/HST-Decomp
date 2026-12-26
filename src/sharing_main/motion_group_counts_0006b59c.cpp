/* HSTMATCH module=hstp_trans_main.prx start=0x0006b59c end=0x0006b76c symbol=FUN_0006b59c lang=c++ */
/* Clone of src/eboot/motion_group_counts_0006a070.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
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
CountIterator FUN_0006c6dc(CountMap *map, const int *key);
CountPair *FUN_0006c64c(CountMap *map, const int *key);
void FUN_0006ce70(CountMap *map);
InsertResult FUN_0006ceb0(CountMap *map, const CountPair *pair);
}
struct CountMap {
    int compare;
    CountNode *root;        /* 0x04, the end node starts here */
    int size;
    CountIterator Find(const int &key) { return FUN_0006c6dc(this, &key); }
    CountIterator End() { return CountIterator((CountNode *)&root); }
    int &operator[](const int &key) { return FUN_0006c64c(this, &key)->second; }
    InsertResult Insert(const CountPair &pair) { return FUN_0006ceb0(this, &pair); }
    void Clear() { FUN_0006ce70(this); }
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
void FUN_000652ac(SetIterator *it);
void FUN_0006cb6c(SetIterator *it);
}
inline SetIterator &SetIterator::operator++() { FUN_000652ac(this); return *this; }
inline SetIterator &SetIterator::operator--() { FUN_0006cb6c(this); return *this; }
extern "C" {
void FUN_0006a70c(const char *, ...);
extern const char DAT_003771f4[], DAT_00377244[]; /* the message and the file of an assertion */
extern const char DAT_00377290[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0006a70c(DAT_003771f4, text, DAT_00377244, line); for (;;) {} }

struct SetList {
    unsigned count;         /* 0x00 */
    char pad04[8];
    SetNode *first;         /* 0x0c */
    SetIterator Begin() { return SetIterator(first); }
    MotionSet &At(int index);
};
extern "C" SetList *DAT_003daf68;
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
    ASSERT(index >= 0 && index < count, DAT_00377290, 204);
    SetIterator it = Begin();
    Advance(it, index, Tag());
    return *it;
}

extern "C" void FUN_0006b59c(int index)
{
    MotionSet &set = DAT_003daf68->At(index);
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
