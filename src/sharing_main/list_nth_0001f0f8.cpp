/* HSTMATCH module=hstp_trans_main.prx start=0x0001f0f8 end=0x0001f1cc symbol=FUN_0001f0f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
extern "C" {
extern const char DAT_0037521c[];
extern const char DAT_0037532c[];
extern const char DAT_0037525c[];
void FUN_0001ecfc(const char *, ...);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0001ecfc(DAT_0037521c, txt, DAT_0037525c, line); for (;;) {} } } while (0)

struct ListNode_0001f0f8 {
    ListNode_0001f0f8 *prev;
    ListNode_0001f0f8 *next;
    void *val;
};

struct ListIter_0001f0f8 {
    ListNode_0001f0f8 *node;
    ListIter_0001f0f8(ListNode_0001f0f8 *n) : node(n) {}
    ListIter_0001f0f8 &operator++() { node = node->next; return *this; }
    void *operator*() const { return node->val; }
};

struct Obj_0001f0f8 {
    char pad[0x8];
    unsigned int size;
    char pad2[0x4];
    ListNode_0001f0f8 *head;
    ListIter_0001f0f8 begin() { return ListIter_0001f0f8(head); }
};

extern "C" void *FUN_0001f0f8(Obj_0001f0f8 *self, int idx)
{
    HST_ASSERT((unsigned int)idx < self->size, DAT_0037532c, 266);
    ListIter_0001f0f8 it = self->begin();
    for (int i = 0; i < idx; i++) {
        ++it;
    }
    return *it;
}
