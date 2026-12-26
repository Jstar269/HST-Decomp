/* HSTMATCH module=hstp_trans_main.prx start=0x00159fc4 end=0x0015a3f0 symbol=FUN_00159fc4 lang=c++ helpers=FUN_00157280@0x00157280-0x001572ac */
/* Reconstruction by an AI agent: port of expr_eval_0014e11c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* The conditional command of the talk scripts: works out its expression, operator by operator in the order of their
   priority, and pushes on the block stack whether the following block runs, is left out, or lies in a block that is
   left out itself. */
#define DebugPrint FUN_00157280
#define StackInsert FUN_0015b43c
#define TermListCopyHead FUN_0015b6cc
#define TermListAppend FUN_0015b064
#define TermListInit FUN_0015b6e4
#define TermListErase FUN_0015b540
#define TermListInsert FUN_0015b5e0
#define Calculate FUN_0015739c
#define SHOW_SCRIPT DAT_003e9630
#define PRIORITIES DAT_0038348c

enum { BLOCK_RUN, BLOCK_SKIP, BLOCK_INACTIVE };

enum Kind { KIND_FIRST, KIND_LAST = 20 };
/* A value or an operator of the expression. */
struct Term {
    virtual ~Term();
    virtual void v1();
    virtual void v2();
    virtual int Eval(int context);

    Kind op;                 /* 0x04 */
};

template <class T> struct Node;

template <class T> struct NodeBase {
    Node<T> *prev;
    Node<T> *next;
};

template <class T> struct Node : NodeBase<T> {
    T value;                /* 0x08 */
};

template <class T> struct Iter {
    NodeBase<T> *node;
    Iter() {}
    Iter(NodeBase<T> *n) : node(n) {}
    Iter(const Iter &o) : node(o.node) {}
    T &operator*() const { return ((Node<T> *)node)->value; }
    Iter &operator++()
    {
        node = node->next;
        return *this;
    }
    Iter &operator--()
    {
        node = node->prev;
        return *this;
    }
};

template <class T> inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.node == b.node; }
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return a.node != b.node; }

struct TermList;
struct BlockStack;

extern "C" {
static void DebugPrint(...) { }
Iter<int> StackInsert(BlockStack *, Iter<int>, const int &);
void TermListCopyHead(TermList *, const TermList *);
void TermListAppend(TermList *, NodeBase<Term *> *, NodeBase<Term *> *);
void TermListInit(TermList *);
Iter<Term *> TermListErase(TermList *, Iter<Term *>, Iter<Term *>);
Iter<Term *> TermListInsert(TermList *, Iter<Term *>, Term *const &);
Term *Calculate(Term *, Term *, Term *, int context);
}

struct BlockStack {
    int count;
    NodeBase<int> tail;

    int size() const { return count; }
    Iter<int> end() { return Iter<int>(&tail); }
    void push_back(const int &value) { StackInsert(this, &tail, value); }
    void Push(int block) { push_back(block); }
    int Top() { return size() > 0 ? tail.prev->value : 0; }
};

struct TermList {
    unsigned count;
    NodeBase<Term *> tail;

    TermList() { TermListInit(this); }
    TermList(const TermList &o)
    {
        TermListCopyHead(this, &o);
        Iter<Term *> last((NodeBase<Term *> *)&o.tail);
        TermListAppend(this, last.node->next, last.node);
    }
    void push_back(Term *const &value) { TermListInsert(this, end(), value); }
    Iter<Term *> insert(Iter<Term *> pos, Term *const &value) { return TermListInsert(this, pos, value); }
    Iter<Term *> Put(const Iter<Term *> &pos, Term *const &value) { return insert(pos, value); }
    void Destroy() { clear(); }
    void clear() { Erase(); }
    void Erase() { TermListErase(this, tail.next, &tail); }
    unsigned size() const { return count; }
    Iter<Term *> begin() { return Iter<Term *>(tail.next); }
    Iter<Term *> end()
    {
        NodeBase<Term *> *n = &tail;
        return Iter<Term *>(n);
    }
    Term *&front() { return *begin(); }
};

struct Command {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const char *Name();

    int unk4;
    TermList terms;         /* 0x08 */
};

struct Context {
    int unk0;
    char pad04[0x18 - 0x04];
    BlockStack blocks;      /* 0x18 */
};

extern "C" {
extern unsigned char SHOW_SCRIPT;
extern const char DAT_003834cc[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0038350c[];   /* "script_command.cpp" */
extern const char DAT_00383794[];   /* "calcList.size() % 2 == 1" */
extern const char DAT_003837b0[];   /* "std::distance(calcList.begin(), it) >= 1" */
extern const char DAT_003837dc[];   /* "std::distance(it, calcList.end()) >= 2" */
extern const char DAT_003836b8[];   /* "SCRIPT: " */
extern const char DAT_003836c4[];   /* "  " */
extern const char DAT_00383804[];   /* " -> \n" */
extern const char DAT_0038380c[];   /* " XX \n" */
extern int PRIORITIES[];
}

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { DebugPrint(DAT_003834cc, text, DAT_0038350c, line); for (;;) {} } } while (0)

#pragma inline_depth(8)

inline bool operator<(Kind a, Kind b) { return PRIORITIES[a] < PRIORITIES[b]; }
struct LowerPriority {
    bool operator()(Term *const &a, Term *const &b) const { return a->op < b->op; }
};
template <class I, class C> inline I MaxElement(I first, I last, C comp)
{
    I best = first;
    if (first != last) {
        I p = first;
        while (++p != last)
            if (comp(*best, *p))
                best = p;
    }
    return best;
}
/* The number of steps from one place of a list to another. */
template <class I> inline int Distance(I first, I last)
{
    int n = 0;
    for (; first != last; ++first)
        n++;
    return n;
}
template <class I> inline int DistanceOf(const I &a, const I &b) { return Distance(a, b); }
/* The first operator of the highest priority. */
inline Iter<Term *> FindOperator(TermList &terms)
{
    return MaxElement(terms.begin(), terms.end(), LowerPriority());
}

inline bool IsLeftOut(int block) { return block == BLOCK_SKIP || block == BLOCK_INACTIVE; }

inline void ShowIndent(Context *context)
{
    if (SHOW_SCRIPT) {
        DebugPrint(DAT_003836b8);
        for (int i = 0; i < context->blocks.size() + 1; i++)
            DebugPrint(DAT_003836c4);
    }
}

inline void PushBlock(Context *context, int kind) { context->blocks.Push(kind); }

extern "C" int FUN_00159fc4(Command *self, Context *context)
{
    if (IsLeftOut(context->blocks.Top())) {
        PushBlock(context, BLOCK_INACTIVE);
        return 0;
    }
    if (SHOW_SCRIPT) {
        ShowIndent(context);
        DebugPrint(self->Name());
    }
    TermList terms(self->terms);
    TermList results;
    while (terms.size() > 1) {
        HST_ASSERT(terms.size() % 2 == 1, DAT_00383794, 1043);
        Iter<Term *> it = FindOperator(terms);
        Iter<Term *> first = it;
        --first;
        Iter<Term *> last = it;
        ++last;
        HST_ASSERT(DistanceOf(terms.begin(), it) >= 1, DAT_003837b0, 1050);
        HST_ASSERT(DistanceOf(it, terms.end()) >= 2, DAT_003837dc, 1051);
        --it;
        Term *left = *it;
        ++it;
        Term *op = *it;
        ++it;
        Term *right = *it;
        ++last;
        it = TermListErase(&terms, first, last);
        Term *result = Calculate(left, op, right, context->unk0);
        terms.Put(it, result);
        results.push_back(result);
    }
    if (terms.front()->Eval(context->unk0)) {
        PushBlock(context, BLOCK_RUN);
        if (SHOW_SCRIPT)
            DebugPrint(DAT_00383804);
    } else {
        PushBlock(context, BLOCK_SKIP);
        if (SHOW_SCRIPT)
            DebugPrint(DAT_0038380c);
    }
    Iter<Term *> end = results.end();
    for (Iter<Term *> it = results.begin(); it != end; ++it)
        delete *it;
    results.Destroy();
    terms.Destroy();
    return 0;
}
