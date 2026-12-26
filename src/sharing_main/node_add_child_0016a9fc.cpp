/* HSTMATCH module=hstp_trans_main.prx start=0x0016a9fc end=0x0016aae4 symbol=FUN_0016a9fc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane q2, Claude Sonnet 5.6, starting from the drafts of lanes pn3 and p6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the unused volatile copy of the returned pointer stands for the dead store in the game, and the unused empty tag of push_back for its stack slot. */
/* Scene tree: makes a node the last child of another and returns where it stands in the list of children, or the end of
   the list when there is no node. */
struct Node;

struct EmptyTag {};

struct NodeIterator {
    Node **ptr;
    NodeIterator(Node **p) : ptr(p) {}
    NodeIterator &operator-=(int n)
    {
        ptr -= n;
        return *this;
    }
};
inline NodeIterator operator-(NodeIterator it, int n)
{
    NodeIterator result = it;
    result -= n;
    return result;
}

struct Allocator {};
struct NodeList;
extern "C" void FUN_0016c824(NodeList *list, Node *const *value, Allocator allocator);

/* Growing array of nodes. */
struct NodeList {
    Node **data;
    unsigned size;
    unsigned capacity;
    NodeIterator end() { return NodeIterator(data + size); }
    void push_back(Node *const &value, EmptyTag = EmptyTag())
    {
        if (size < capacity) {
            ++size;
            unsigned index = size - 1;
            data[index] = value;
        } else {
            FUN_0016c824(this, &value, Allocator());
        }
    }
};

struct Node {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int check();
    Node *parent;
    char unk08[8];
    char flag;          /* 0x10 */
    NodeList children;  /* 0x14 */
};

extern "C" NodeIterator FUN_0016a9fc(Node *self, Node *child)
{
    if (child != 0) {
        child->parent = self;
        if (child->check() != 0)
            child->flag = 0;
        self->children.push_back(child);
        NodeIterator last = self->children.end() - 1;
        Node **volatile unused = last.ptr;
        return last;
    }
    return self->children.end();
}
