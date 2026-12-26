/* HSTMATCH module=EBOOT.BIN start=0x0014e00c end=0x0014e11c symbol=__dt__10C_0014e00cFv lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6; rewritten as a class destructor by Claude Opus 5.6) from the earlier draft wip/cleanup_self_0014e00c.c; exact match verified; names and types await human review. */
#pragma inline_depth(8)

/* An object the list owns. */
struct OwnedObject {
    virtual ~OwnedObject();
};

struct ListNode {
    ListNode *prev;          /* 0x00 */
    ListNode *next;          /* 0x04 */
    OwnedObject *object;     /* 0x08 */
};

/* Position in the list. */
struct ListIterator {
    ListNode *node;
    ListIterator() {}
    ListIterator(ListNode *n) : node(n) {}
    ListIterator(const ListIterator &other) : node(other.node) {}
    OwnedObject *&operator*() const { return node->object; }
    ListIterator &operator++()
    {
        node = node->next;
        return *this;
    }
};

static inline bool operator!=(const ListIterator &a, const ListIterator &b) { return a.node != b.node; }

/* Removes the nodes of a range; returns the position after it. */
extern "C" ListIterator FUN_0014f540(void *list, ListIterator first, ListIterator last);

/* Circular doubly linked list; the sentinel node's links are the two words after the size. The library builds it
   in three levels, each with a destructor of its own. */
struct ListBase {
    int size;                /* 0x00 */
    ListNode *sentinel_prev; /* 0x04 */
    ListNode *sentinel_next; /* 0x08 the first node */
    ListIterator begin() { return ListIterator(sentinel_next); }
    ListIterator end() { return ListIterator((ListNode *)&sentinel_prev); }
    void clear() { FUN_0014f540(this, begin(), end()); }
    ~ListBase() { clear(); }
};

struct ListLayer : ListBase {
    ~ListLayer() {}
};

struct ObjectList : ListLayer {
    ~ObjectList() {}
};

/* Deletes the object it is called with. */
struct DeleteObject {
    void operator()(OwnedObject *object) const { delete object; }
};

template <class Iterator, class Function>
static inline Function ForEach(Iterator first, Iterator last, Function function)
{
    for (; first != last; ++first) {
        function(*first);
    }
    return function;
}

class B_0030840c {
public:
    virtual void key_0030840c();
    virtual ~B_0030840c() {}
};

/* The object that owns the list. */
class C_0014e00c : public B_0030840c {
public:
    virtual void key_0014e00c();
    int unk04;               /* 0x04 */
    ObjectList objects;      /* 0x08 */
    virtual ~C_0014e00c();
};

/* Deletes every object and empties the list. */
C_0014e00c::~C_0014e00c()
{
    ForEach(objects.begin(), objects.end(), DeleteObject());
    objects.clear();
}
