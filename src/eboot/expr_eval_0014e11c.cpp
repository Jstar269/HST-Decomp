/* HSTMATCH module=EBOOT.BIN start=0x0014e11c end=0x0014e49c symbol=FUN_0014e11c lang=c++ helpers=FUN_0014c610@0x0014c610-0x0014c63c */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
/* The conditional command of the talk scripts: works out its expression, operator by operator in the order of their
   priority, and pushes on the block stack whether the following block runs, is left out, or lies in a block that is
   left out itself. */
#define DebugPrint FUN_0014c610
#define StackInsert FUN_0014f43c
#define TermListCopyHead FUN_0014f6cc
#define TermListAppend FUN_0014f064
#define TermListInit FUN_0014f6e4
#define TermListErase FUN_0014f540
#define TermListInsert FUN_0014f5e0
#define Calculate FUN_0014ba88
#define SHOW_SCRIPT DAT_003402f0
#define PRIORITIES DAT_002dc134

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
extern const char DAT_002dc240[];   /* "SCRIPT: " */
extern const char DAT_002dc24c[];   /* "  " */
extern const char DAT_002dc31c[];   /* " -> \n" */
extern const char DAT_002dc324[];   /* " XX \n" */
extern int PRIORITIES[];
}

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
/* The first operator of the highest priority. */
inline Iter<Term *> FindOperator(TermList &terms)
{
    return MaxElement(terms.begin(), terms.end(), LowerPriority());
}


inline bool IsLeftOut(int block) { return block == BLOCK_SKIP || block == BLOCK_INACTIVE; }

inline void ShowIndent(Context *context)
{
    if (SHOW_SCRIPT) {
        DebugPrint(DAT_002dc240);
        for (int i = 0; i < context->blocks.size() + 1; i++)
            DebugPrint(DAT_002dc24c);
    }
}

inline void PushBlock(Context *context, int kind) { context->blocks.Push(kind); }

extern "C" int FUN_0014e11c(Command *self, Context *context)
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
        Iter<Term *> it = FindOperator(terms);
        Iter<Term *> first = it;
        --first;
        Iter<Term *> last = it;
        ++last;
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
            DebugPrint(DAT_002dc31c);
    } else {
        PushBlock(context, BLOCK_SKIP);
        if (SHOW_SCRIPT)
            DebugPrint(DAT_002dc324);
    }
    Iter<Term *> end = results.end();
    for (Iter<Term *> it = results.begin(); it != end; ++it)
        delete *it;
    results.Destroy();
    terms.Destroy();
    return 0;
}
