/* HSTMATCH module=EBOOT.BIN start=0x0001f300 end=0x0001f394 symbol=FUN_0001f300 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct ListNode_0001f300 {
    ListNode_0001f300 *prev;
    ListNode_0001f300 *next;
    void *val;
};
struct ListIter_0001f300 {
    ListNode_0001f300 *node;
    ListIter_0001f300(ListNode_0001f300 *n) : node(n) {}
    ListIter_0001f300 &operator++() { node = node->next; return *this; }
    void *operator*() const { return node->val; }
};
struct Obj_0001f300 {
    char pad[0x10];
    ListNode_0001f300 *head;
    ListIter_0001f300 begin() { return ListIter_0001f300(head); }
};
extern "C" void *FUN_0001f300(Obj_0001f300 *self, int idx)
{
    ListIter_0001f300 it = self->begin();
    for (int i = 0; i < idx; i++) {
        ++it;
    }
    return *it;
}
