/* HSTMATCH module=EBOOT.BIN start=0x0001f0f0 end=0x0001f1fc symbol=__dt__12Obj_0001f0f0Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Obj_0001f0f0;
struct ListNode_0001f0f0 {
    ListNode_0001f0f0 *prev;
    ListNode_0001f0f0 *next;
    Obj_0001f0f0 *val;
};
struct ListIter_0001f0f0 {
    ListNode_0001f0f0 *node;
    ListIter_0001f0f0() {}
    ListIter_0001f0f0(ListNode_0001f0f0 *n) : node(n) {}
    ListIter_0001f0f0(const ListIter_0001f0f0 &o) : node(o.node) {}
};
struct List_0001f0f0;
extern "C" ListIter_0001f0f0 FUN_0001f6ec(List_0001f0f0 *list, ListIter_0001f0f0 pos);
extern "C" ListIter_0001f0f0 FUN_0001f64c(List_0001f0f0 *list, ListIter_0001f0f0 first, ListIter_0001f0f0 last);
struct ListInner_0001f0f0 {
    int count;
    ListNode_0001f0f0 end_node;
    ~ListInner_0001f0f0() {
        FUN_0001f64c(reinterpret_cast<List_0001f0f0 *>(this), ListIter_0001f0f0(end_node.next), ListIter_0001f0f0(&end_node));
    }
};
struct ListMid_0001f0f0 {
    ListInner_0001f0f0 inner;
};
struct List_0001f0f0 {
    ListMid_0001f0f0 mid;
};
extern "C" int DAT_0030fe5c;
extern "C" void *DAT_00306f60;
extern "C" void FUN_0001f294(void);

struct DepthGuard_0001f0f0 {
    DepthGuard_0001f0f0() { DAT_0030fe5c++; }
    ~DepthGuard_0001f0f0() { DAT_0030fe5c--; }
};

class Obj_0001f0f0 {
public:
    void *vptr;
    int f4;
    List_0001f0f0 list;
    ListNode_0001f0f0 *cur;
    Obj_0001f0f0 *parent;
    ~Obj_0001f0f0();
};

Obj_0001f0f0::~Obj_0001f0f0()
{
    vptr = &DAT_00306f60;
    {
        DepthGuard_0001f0f0 guard;
        FUN_0001f294();
        if (parent != 0) {
            ListNode_0001f0f0 *end = &parent->list.mid.inner.end_node;
            for (ListNode_0001f0f0 *it = end->next; it != end; it = it->next) {
                if (it->val == this) {
                    FUN_0001f6ec(&parent->list, ListIter_0001f0f0(it));
                    break;
                }
            }
        }
    }
    f4 = 0;
}
