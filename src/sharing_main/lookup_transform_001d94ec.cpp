/* HSTMATCH module=hstp_trans_main.prx start=0x001d94ec end=0x001d980c symbol=FUN_001d94ec lang=c++ */
/* Reconstruction by an AI agent: port of lookup_transform_001caee4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Quat {
    float x, y, z, w;
};

struct Node {
    int id;
    char pad4[0x30 - 4];
    Quat rot;
    Vec4 pos;
};

struct NodeList {
    Node *begin;
    int count;
    int cap;
};

struct Scene {
    char pad[0x9ec];
    Node *nodes;
    int count;
};

struct Obj {
    char pad[0xa0];
    Vec4 posA;
    Vec4 posB;
    char padc0[0xd0 - 0xc0];
    int fd0;
};

struct Pred {};

struct Alloc {};

struct Holder {
    Alloc a;
    NodeList l;
};

extern Scene *DAT_003e48b4;
extern Quat DAT_002cc280;

extern "C" {
void FUN_00022440(Vec4 *out, const Vec4 *v, const Quat *q);
void FUN_001dcb1c(NodeList *out, Node *first, Node *last, Pred p);
void FUN_00152db8(NodeList *v, int f);
}

static inline bool Same(Node *a, Node *b) { return a == b; }
static inline bool Differ(Node *a, Node *b) { return !Same(a, b); }

static inline void Set(Vec4 *d, Vec4 v) { *d = v; }

extern "C" int FUN_001d94ec(Obj *o, int id, Vec4 *pos, Vec4 *out)
{
    Holder all;
    Holder near;
    Pred p1;
    Pred p2;
    Vec4 t1;
    Vec4 t2;
    Vec4 t3;
    Vec4 t4;
    if (id == 1000) {
        *pos = o->posA;
        FUN_00022440(&t1, pos, &DAT_002cc280);
        Set(out, t1);
        return 1;
    }
    if (id == 1001) {
        *pos = o->posB;
        FUN_00022440(&t2, pos, &DAT_002cc280);
        Set(out, t2);
        return 1;
    }
    all.l.begin = 0;
    all.l.count = 0;
    all.l.cap = 0;
    FUN_001dcb1c(&all.l, DAT_003e48b4->nodes, DAT_003e48b4->nodes + DAT_003e48b4->count, p1);
    {
        Node *e = all.l.begin;
        Node *end = all.l.begin + all.l.count;
        for (; Differ(e, end); e++) {
            if (e->id == id) {
                *pos = e->pos;
                FUN_00022440(&t3, pos, &e->rot);
                Set(out, t3);
                FUN_00152db8(&all.l, 0);
                return 1;
            }
        }
    }
    if (-10 < id && id < 1) {
        int key = -o->fd0;
        near.l.begin = 0;
        near.l.count = 0;
        near.l.cap = 0;
        FUN_001dcb1c(&near.l, DAT_003e48b4->nodes, DAT_003e48b4->nodes + DAT_003e48b4->count, p2);
        Node *e = near.l.begin;
        Node *end = near.l.begin + near.l.count;
        for (; Differ(e, end); e++) {
            if (e->id == key) {
                *pos = e->pos;
                FUN_00022440(&t4, pos, &e->rot);
                Set(out, t4);
                FUN_00152db8(&near.l, 0);
                FUN_00152db8(&all.l, 0);
                return 1;
            }
        }
        FUN_00152db8(&near.l, 0);
    }
    FUN_00152db8(&all.l, 0);
    return 0;
}
