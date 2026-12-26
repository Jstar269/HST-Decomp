/* HSTMATCH module=EBOOT.BIN start=0x0001f558 end=0x0001f634 symbol=FUN_0001f558 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Obj_0001f558;
struct ListNode_0001f558 {
    ListNode_0001f558 *prev;
    ListNode_0001f558 *next;
    Obj_0001f558 *val;
};
struct ListIter_0001f558 {
    ListNode_0001f558 *node;
    ListIter_0001f558() {}
    ListIter_0001f558(ListNode_0001f558 *n) : node(n) {}
    ListIter_0001f558(const ListIter_0001f558 &o) : node(o.node) {}
};
struct Obj_0001f558 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a1, int a2, int a3);
    int f4;
    int count;
    ListNode_0001f558 end_node;
    ListNode_0001f558 *cur;
    ListIter_0001f558 begin() { return ListIter_0001f558(end_node.next); }
    ListIter_0001f558 end() { return ListIter_0001f558(&end_node); }
};

extern "C" void FUN_0001f558(Obj_0001f558 *self, int a1, int a2, int a3)
{
    self->v4(a1, a2, a3);
    if (self->count != 0) {
        ListNode_0001f558 *it = self->begin().node;
        ListNode_0001f558 **cur = &self->cur;
        ListNode_0001f558 *end = self->end().node;
        self->cur = it;
        while (it != end) {
            FUN_0001f558(it->val, a1, a2, a3);
            if (self->count == 0) break;
            if (*cur == &self->end_node) break;
            if (*cur == it) {
                *cur = (*cur)->next;
            }
            it = *cur;
        }
        *cur = &self->end_node;
    }
}
