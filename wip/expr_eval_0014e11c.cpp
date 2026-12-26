/* HSTMATCH module=EBOOT.BIN start=0x0014e11c end=0x0014e49c symbol=FUN_0014e11c lang=c++ helpers=FUN_0014c610@0x0014c610-0x0014c63c */
/* Reconstruction by an AI agent from the disassembly; near miss, not exact. */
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

/* A value or an operator of the expression. */
struct Term {
    virtual ~Term();
    virtual void v1();
    virtual void v2();
    virtual int Eval(int context);

    int op;                 /* 0x04 */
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
    Iter operator++(int)
    {
        Iter old = *this;
        ++*this;
        return old;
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
        const NodeBase<Term *> *last = &o.tail;
        TermListAppend(this, last->next, (NodeBase<Term *> *)last);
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

struct LowerPriority {
    bool operator()(Iter<Term *> a, Iter<Term *> b) const { return PRIORITIES[(*a)->op] < PRIORITIES[(*b)->op]; }
};

template <class I> inline I MaxElement(const I &f, const I &l)
{
    I first = f;
    I last = l;
    I best = first;
    if (first != last) {
        first++;
        while (first != last) {
            I here = first++;
            if (LowerPriority()(best, here))
                best = here;
        }
    }
    return best;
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

inline Term *TakeNext(Iter<Term *> &p) {
    Term *term = *p;
    ++p;
    return term;
}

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
        Iter<Term *> it = MaxElement(terms.begin(), terms.end());
        Iter<Term *> first = it;
        --first;
        Iter<Term *> p = first;
        Term *left = *p;
        ++p;
        Term *op = *p;
        ++p;
        Term *right = *p;
        ++it;
        ++it;
        it = TermListErase(&terms, first, it);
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
// NEAR MISS 2026-12-25 (second attempt): 224/224 words, 20 differ: 11 in the search loop, the others three stack slots that
// are 4 too low (constant 132, push result 140/136). Everything else is exact. Replaces the first form of this file.
// How the frame was solved: this compiler hands out stack slots by inline round. Round 0 is the function itself (named
// iterators it, first, p, then result, then temporaries), round 1 the bodies of functions called from it, round 2 the
// bodies called from those, and so on. So PushBlock > Push > push_back and Destroy > clear > Erase are each as deep as
// they are to put their slots in the right round. A local pointer in end() gives the hoisted s0/s1.
// Open: the search loop. Retail has no copy of `first` (a2 = first, a3 = best, a1 = first->op, v1 = best->op, and the next
// load comes after the test), but two iterator slots of round 2 (sp+128, sp+124) that only a used `first++` gives here.
// With the plain std::max_element loop the slots are missing and first/best are a1/a2 (42 words). No effect: order of the
// arguments, by value/reference/iterator, named ints or pointers, functor, function pointer, wrapper class, max or min.
// The Sharing twin is 0x159fc4 (1068 bytes) with three asserts, script_command.cpp lines 1043, 1050, 1051.
