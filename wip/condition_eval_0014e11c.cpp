/* HSTMATCH module=EBOOT.BIN start=0x0014e11c end=0x0014e49c symbol=FUN_0014e11c lang=c++ helpers=FUN_0014c610@0x0014c610-0x0014c63c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); near miss, see the end; names and types await human review. */
/* Evaluate the condition of an if of the script: the operators of the expression are worked off by priority, and the
   result goes on the stack of states (0 = run the block, 1 = skip it, 2 = inside a skipped block). */
#pragma exceptions off
#pragma inline_depth(8)
struct Term {
    virtual ~Term();                                      /* 0x08 */
    virtual void unk0c();
    virtual void unk10();
    virtual int IsTrue(void *script);                     /* 0x14 */

    int kind;                 /* 0x04 */
};

struct Node {
    Node *prev;               /* 0x00 */
    Node *next;               /* 0x04 */
    Term *value;              /* 0x08 */
};

struct Iter {
    Node *node;

    Iter() {}
    Iter(Node *n) : node(n) {}
    Iter(const Iter &o) : node(o.node) {}
    Term *&operator*() const { return node->value; }
    Iter &operator++() { node = node->next; return *this; }
    Iter &operator--() { node = node->prev; return *this; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
static inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct TermList;
struct StateList;

struct StateNode {
    StateNode *prev;
    StateNode *next;
    int value;
};

struct StateIter {
    StateNode *node;
    StateIter(StateNode *n) : node(n) {}
};

extern "C" {
extern bool DAT_003402f0;             /* trace */
extern char DAT_002dc240[], DAT_002dc24c[], DAT_002dc31c[], DAT_002dc324[];
extern int DAT_002dc134[];            /* priority of each kind of term */
static void FUN_0014c610(...) {}
StateIter FUN_0014f43c(StateList *, const StateIter &at, const int &x);
void FUN_0014f6cc(TermList *, const TermList *);
void FUN_0014f064(TermList *, Node *first, Node *last);
void FUN_0014f6e4(TermList *);
Iter FUN_0014f540(TermList *, Iter first, Iter last);
Iter FUN_0014f5e0(TermList *, Iter at, Term *const &x);
Term *FUN_0014ba88(Term *left, Term *operation, Term *right, void *script);
}

struct TermList {
    unsigned int count;       /* 0x00 */
    Node *last;               /* 0x04, the links of the end node */
    Node *first;              /* 0x08 */

    TermList() { FUN_0014f6e4(this); }
    TermList(const TermList &o)
    {
        FUN_0014f6cc(this, &o);
        FUN_0014f064(this, o.begin().node, o.end().node);
    }
    void Clear() { FUN_0014f540(this, begin(), end()); }
    void Clear2() { Clear(); }
    void Destroy() { Clear2(); }
    Iter begin() const { return Iter(first); }
    Iter end() const { Node *n = (Node *)&last; return Iter(n); }
    unsigned int size() const { return count; }
    Iter insert2(Iter at, Term *const &x) { return FUN_0014f5e0(this, at, x); }
    Iter insert(Iter at, Term *const &x) { return insert2(at, x); }
    void push_back(Term *const &x) { FUN_0014f5e0(this, end(), x); }
};

struct StateList {
    int count;                /* 0x00 */
    StateNode *last;          /* 0x04 */
    StateNode *first;         /* 0x08 */

    int back() const { return last->value; }
    void insert(const int &x) { FUN_0014f43c(this, StateIter((StateNode *)&last), x); }
    void push_back(int x) { insert(x); }
};

struct Script {
    void *owner;              /* 0x00 */
    char pad04[0x18 - 0x04];
    StateList states;         /* 0x18 */

    void PushState(int state) { states.push_back(state); }
};

struct Condition {
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual const char *Text();                           /* 0x1c */

    int unk04;
    TermList terms;           /* 0x08 */
};

struct LowerPriority {
    bool operator()(Term *const &a, Term *const &b) const { return DAT_002dc134[a->kind] < DAT_002dc134[b->kind]; }
};

template <class Compare>
static inline Iter MaxElement(Iter first, Iter last, Compare less)
{
    Iter best = first;
    if (first != last) {
        for (Iter i = first; ++i != last;) {
            if (less(*best, *i))
                best = i;
        }
    }
    return best;
}

static inline Iter FindOperation(TermList &list) { Iter first = list.begin(); return MaxElement(first, list.end(), LowerPriority()); }
static inline bool IsState(int a, int b) { return a == b; }

extern "C" int FUN_0014e11c(Condition *self, float time, Script *script)
{
    const int state = script->states.count > 0 ? script->states.back() : 0;
    bool skip = IsState(state, 1);
    if (!skip)
        skip = IsState(state, 2);
    if (skip) {
        script->PushState(2);
        return 0;
    }
    if (DAT_003402f0) {
        if (DAT_003402f0) {
            FUN_0014c610(DAT_002dc240);
            for (int i = 0; i < script->states.count + 1; i++)
                FUN_0014c610(DAT_002dc24c);
        }
        FUN_0014c610(self->Text());
    }
    TermList terms(self->terms);
    TermList results;
    while (terms.size() > 1) {
        Iter it = FindOperation(terms);
        Iter first = it;
        --first;
        Iter i = first;
        Term *left = *i;
        ++i;
        Term *operation = *i;
        ++i;
        Term *right = *i;
        ++it;
        ++it;
        it = FUN_0014f540(&terms, first, it);
        Term *result = FUN_0014ba88(left, operation, right, script->owner);
        terms.insert(it, result);
        results.push_back(result);
    }
    if ((*terms.begin())->IsTrue(script->owner)) {
        script->PushState(0);
        if (DAT_003402f0)
            FUN_0014c610(DAT_002dc31c);
    } else {
        script->PushState(1);
        if (DAT_003402f0)
            FUN_0014c610(DAT_002dc324);
    }
    for (Iter end = results.end(), i = results.begin(); i != end; ++i)
        delete *i;
    results.Destroy();       /* the destructors, written as calls: MWCC would emit an unplaced copy of them */
    terms.Destroy();
    return 0;
}
// NEAR 19 words of 224 differ, 21 aligned (lane small, 2026-12-25; was 142): same length, every stack slot right. Two places are open: the copy
// constructor's call of FUN_0014f064 (retail sets a2 before the jal and a0 in the delay slot, ours the other way round), and the largest-element
// loop, whose temporaries are one register too low (retail keeps the kind of *i in a1, best in a3 and i in a2; ours has a2 and a1).
