/* HSTMATCH module=hstp_trans_main.prx start=0x00159eb4 end=0x00159fc4 symbol=__dt__10C_00159eb4Fv lang=c++ */
/* Twin of src/eboot/object_list_owner_dtor_0014e00c.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6; rewritten by Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern "C" ListIterator FUN_0015b540(void *list, ListIterator first, ListIterator last);

/* Circular doubly linked list; the sentinel node's links are the two words after the size. The library builds it
   in three levels, each with a destructor of its own. */
struct ListBase {
    int size;                /* 0x00 */
    ListNode *sentinel_prev; /* 0x04 */
    ListNode *sentinel_next; /* 0x08 the first node */
    ListIterator begin() { return ListIterator(sentinel_next); }
    ListIterator end() { return ListIterator((ListNode *)&sentinel_prev); }
    void clear() { FUN_0015b540(this, begin(), end()); }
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

class B_003b16d8 {
public:
    virtual void key_003b16d8();
    virtual ~B_003b16d8() {}
};

/* The object that owns the list. */
class C_00159eb4 : public B_003b16d8 {
public:
    virtual void key_00159eb4();
    int unk04;               /* 0x04 */
    ObjectList objects;      /* 0x08 */
    virtual ~C_00159eb4();
};

/* Deletes every object and empties the list. */
C_00159eb4::~C_00159eb4()
{
    ForEach(objects.begin(), objects.end(), DeleteObject());
    objects.clear();
}
