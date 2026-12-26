/* HSTMATCH module=EBOOT.BIN start=0x0001f21c end=0x0001f294 symbol=FUN_0001f21c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct ListNode_0001f21c {
    ListNode_0001f21c *prev;
    ListNode_0001f21c *next;
    void *val;
};
struct ListIter_0001f21c {
    ListNode_0001f21c *node;
    ListIter_0001f21c() {}
    ListIter_0001f21c(ListNode_0001f21c *n) : node(n) {}
    ListIter_0001f21c(const ListIter_0001f21c &o) : node(o.node) {}
};
struct List_0001f21c {
    int count;
    ListNode_0001f21c end_node;
    ListNode_0001f21c *cur;
};
struct Obj_0001f21c {
    void *vptr;
    int f4;
    List_0001f21c list;
    Obj_0001f21c *parent;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
};
extern "C" ListIter_0001f21c FUN_0001f75c(List_0001f21c *list, ListIter_0001f21c pos, Obj_0001f21c *const &val);

extern "C" void FUN_0001f21c(Obj_0001f21c *self, Obj_0001f21c *child)
{
    FUN_0001f75c(&self->list, ListIter_0001f21c(&self->list.end_node), child);
    self->list.end_node.val = &self->list.end_node;
    self->list.cur = &self->list.end_node;
    child->parent = self;
    child->f28 = self->f28;
    child->f30 = self->f30;
    child->f38 = self->f38;
}
