/* HSTMATCH module=hstp_trans_main.prx start=0x0001f4a0 end=0x0001f65c symbol=FUN_0001f4a0 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/node_dispatch_0001f558.cpp and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Hands a message to the task and then to its children; a child may remove itself while it is handled. */
struct Obj_0001f4a0;
struct ListNode_0001f4a0 {
    ListNode_0001f4a0 *prev;
    ListNode_0001f4a0 *next;
    Obj_0001f4a0 *val;
};
struct ListIter_0001f4a0 {
    ListNode_0001f4a0 *node;
    ListIter_0001f4a0() {}
    ListIter_0001f4a0(ListNode_0001f4a0 *n) : node(n) {}
    ListIter_0001f4a0(const ListIter_0001f4a0 &o) : node(o.node) {}
};
struct Obj_0001f4a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a1, int a2, int a3);
    int KeyCode;
    int count;
    ListNode_0001f4a0 end_node;
    ListNode_0001f4a0 *cur;
    ListIter_0001f4a0 begin() { return ListIter_0001f4a0(end_node.next); }
    ListIter_0001f4a0 end() { return ListIter_0001f4a0(&end_node); }
};

extern "C" {
extern const char DAT_0037521c[];
extern const char DAT_0037525c[];
extern const char DAT_00375268[];
extern const char DAT_00375370[];
void FUN_0001ecfc(const char *, ...);
}

#define KEYCODE 0x01234567
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0001ecfc(DAT_0037521c, text, DAT_0037525c, line); for (;;) {} } } while (0)

extern "C" void FUN_0001f4a0(Obj_0001f4a0 *self, int a1, int a2, int a3)
{
    HST_ASSERT(self->KeyCode == KEYCODE, DAT_00375268, 448);
    HST_ASSERT(self->cur == self->end().node, DAT_00375370, 449);
    self->v4(a1, a2, a3);
    HST_ASSERT(self->KeyCode == KEYCODE, DAT_00375268, 453);
    if (self->count != 0) {
        ListNode_0001f4a0 *it = self->begin().node;
        ListNode_0001f4a0 **cur = &self->cur;
        ListNode_0001f4a0 *end = self->end().node;
        self->cur = it;
        while (it != end) {
            FUN_0001f4a0(it->val, a1, a2, a3);
            HST_ASSERT(self->KeyCode == KEYCODE, DAT_00375268, 469);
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
