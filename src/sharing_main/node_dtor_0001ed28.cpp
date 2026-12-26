/* HSTMATCH module=hstp_trans_main.prx start=0x0001ed28 end=0x0001ef14 symbol=__dt__12Obj_0001ed28Fv lang=c++ */
/* Reconstruction by an AI agent from src/eboot/node_dtor_0001f0f0.cpp and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Destructor of a task: takes it out of its parent's list of children. */
struct Obj_0001ed28;
struct ListNode_0001ed28 {
    ListNode_0001ed28 *prev;
    ListNode_0001ed28 *next;
    Obj_0001ed28 *val;
};
struct ListIter_0001ed28 {
    ListNode_0001ed28 *node;
    ListIter_0001ed28() {}
    ListIter_0001ed28(ListNode_0001ed28 *n) : node(n) {}
    ListIter_0001ed28(const ListIter_0001ed28 &o) : node(o.node) {}
};
struct List_0001ed28;
extern "C" {
ListIter_0001ed28 FUN_0001f714(List_0001ed28 *list, ListIter_0001ed28 pos);
ListIter_0001ed28 FUN_0001f674(List_0001ed28 *list, ListIter_0001ed28 first, ListIter_0001ed28 last);
extern int DAT_003b915c;
extern void *DAT_003b022c;
extern const char DAT_0037521c[];
extern const char DAT_0037525c[];
extern const char DAT_00375268[];
extern const char DAT_0037527c[];
extern const char DAT_0037529c[];
void FUN_0001ecfc(const char *, ...);
void FUN_0001f054(void);
}

#define KEYCODE 0x01234567
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0001ecfc(DAT_0037521c, text, DAT_0037525c, line); for (;;) {} } } while (0)

struct ListInner_0001ed28 {
    int count;
    ListNode_0001ed28 end_node;
    ~ListInner_0001ed28() {
        FUN_0001f674(reinterpret_cast<List_0001ed28 *>(this), ListIter_0001ed28(end_node.next), ListIter_0001ed28(&end_node));
    }
};
struct ListMid_0001ed28 {
    ListInner_0001ed28 inner;
};
struct List_0001ed28 {
    ListMid_0001ed28 mid;
};

struct DepthGuard_0001ed28 {
    DepthGuard_0001ed28() { DAT_003b915c++; }
    ~DepthGuard_0001ed28() { DAT_003b915c--; }
};

class Obj_0001ed28 {
public:
    void *vptr;
    int KeyCode;
    List_0001ed28 list;
    ListNode_0001ed28 *cur;
    Obj_0001ed28 *parent;
    ~Obj_0001ed28();
};

Obj_0001ed28::~Obj_0001ed28()
{
    vptr = &DAT_003b022c;
    HST_ASSERT(KeyCode == KEYCODE, DAT_00375268, 78);
    {
        DepthGuard_0001ed28 guard;
        FUN_0001f054();
        HST_ASSERT(KeyCode == KEYCODE, DAT_00375268, 113);
        if (parent != 0) {
            HST_ASSERT(parent->list.mid.inner.count != 0, DAT_0037527c, 120);
            ListNode_0001ed28 *it = parent->list.mid.inner.end_node.next;
            for (; it != &parent->list.mid.inner.end_node; it = it->next) {
                if (it->val == this) {
                    FUN_0001f714(&parent->list, ListIter_0001ed28(it));
                    break;
                }
            }
            HST_ASSERT(it != &parent->list.mid.inner.end_node, DAT_0037529c, 133);
        }
    }
    KeyCode = 0;
}
