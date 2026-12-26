/* HSTMATCH module=hstp_trans_main.prx start=0x00299518 end=0x00299724 symbol=FUN_00299518 lang=c++ */
/* Reconstruction by an AI agent: port of select_range_00287de4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the byte member of Compare, which nothing sets, and MotionPos, a second pointer class for the added motion; both only give the original stack slots. */
/* Selects a range of an actor's motions. The motions of the key are collected in a sorted vector; the range runs from
   the current one to the wanted one (last when negative). Without a current motion the actor's own one is added and
   merged into its place. With a delay the request is queued as command 0x2f instead. */
struct Motion { float a, b, c, d; };

struct False {};
struct CompareBase {};
struct Compare : CompareBase { char none; };    /* never set: the caller hands its byte on as it is */

struct MotionIter {
    Motion *p;
    MotionIter() {}
    MotionIter(Motion *q) : p(q) {}
};
struct MotionPos {
    Motion *p;
    MotionPos(Motion *q) : p(q) {}
};

struct MotionVec;
struct CmdList;
struct CmdNode;
struct Cmd {
    int type;
    int count;
    int a;
    int b;
    int c;
    int d;
    int e;
};
struct CmdIter {
    CmdNode *n;
    CmdIter(CmdNode *p) : n(p) {}
    CmdIter(const CmdIter &o) : n(o.n) {}
};

struct CmdNode {
    CmdNode *prev;
    CmdNode *next;
};

enum { CMD_SELECT_RANGE = 0x2f };

extern "C" {
extern void *DAT_003f344c;
extern int DAT_003a793c;                        /* lowest index of a range */
void FUN_000ed9b8(MotionVec *v, int flag);      /* destructor */
void FUN_00137e74(MotionVec *v, const Motion *x, False);
void FUN_001d9a6c(MotionVec *out, void *owner, int key);
void FUN_0029aacc(MotionIter first, MotionIter middle, MotionIter last, Compare comp);
CmdIter FUN_0029ace0(CmdList *list, CmdIter pos, const Cmd &c);
}

inline void Construct(Motion *p, const Motion &x)
{
    if (p != 0)
        *p = x;
}

struct MotionVec {
    Motion *data;
    unsigned size;
    unsigned capacity;
    MotionIter begin() { return MotionIter(data); }
    MotionIter end() { return MotionIter(data + size); }
    void Grow(const Motion &x) { FUN_00137e74(this, &x, False()); }
    void push_back(const Motion &x)
    {
        if (size < capacity) {
            Construct(data + size, x);
            ++size;
        } else {
            Grow(x);
        }
    }
};

struct CmdList {
    char alloc[4];
    CmdNode head;
    CmdIter end() { return CmdIter(&head); }
    void push_back(const Cmd &c) { FUN_0029ace0(this, end(), c); }
};

struct Actor {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual Motion *Current();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void Select(Motion *first, int count, int flag);
    char pad04[0x3c];
    int selected;               /* 0x40 */
    char pad44[0x20];
    CmdList commands;           /* 0x64 */
};

inline void Merge(MotionIter first, MotionPos middle, MotionIter last)
{
    if (first.p == middle.p || middle.p == last.p)
        return;
    Compare comp;
    FUN_0029aacc(first, MotionIter(middle.p), last, comp);
}
inline Motion *Advance(Motion *p, int n)
{
    p += n;
    return p;
}
inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }

extern "C" void FUN_00299518(Actor *self, int key, int to, int delay)
{
    if (delay < 1) {
        MotionVec v;
        FUN_001d9a6c(&v, DAT_003f344c, key);
        int current = self->selected;
        int from = current;
        int count = v.size;
        if (to < 0)
            to = count - 1;
        if (!(current < count && to < count)) {
            FUN_000ed9b8(&v, 0);
            return;
        }
        if (to < current) {
            from = to;
            to = current;
        }
        if (from < 0) {
            v.push_back(*self->Current());
            MotionPos added(v.data + v.size - 1);
            Merge(v.begin(), added, v.end());
        }
        int n = to - from + 1;
        from = Max(from, DAT_003a793c);
        if (v.size != 0)
            self->Select(Advance(v.data, from), n, 0);
        self->selected = to;
        FUN_000ed9b8(&v, 0);
    } else {
        Cmd c;
        c.type = CMD_SELECT_RANGE;
        c.count = delay;
        c.a = key;
        c.b = to;
        self->commands.push_back(c);
    }
}
