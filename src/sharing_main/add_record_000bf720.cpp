/* HSTMATCH module=hstp_trans_main.prx start=0x000bf720 end=0x000bf8a8 symbol=FUN_000bf720 lang=c++ helpers=FUN_000bd6f0@0x000bd6f0-0x000bd71c */
/* Clone of src/eboot/add_record_000bc2ac.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (restructured from the near miss wip/FUN_000bf720_near.cpp; the empty variadic log stub 0xba3ac is a same-file static helper placed by helpers=); exact match verified; matching idioms: the 6-char name is a user-ctor struct assigned whole (rolled lb/sb pair loop, node slot not reloaded) and the push is `v->data[Inc(v)] = node` with an inline Inc that does `size += 1; return size - 1;`; names and types await human review. */

extern const char DAT_0037bc84[];
extern const void *DAT_003b0698;

struct Tag {
    char c;
};

struct Name6 {
    char c[6];
    Name6() {}
};

struct Node {
    void *vtable;
    int param2;
    int param3;
    Name6 name;
    char pad[2];
    int dataLen;
    void *data;
    Node() {
        vtable = (void *)&DAT_003b0698;
        data = 0;
    }
};

struct Vector {
    Node **data;
    unsigned int size;
    unsigned int capacity;
    Vector() {
        data = 0;
        size = 0;
        capacity = 0;
    }
};

static inline unsigned Inc(Vector *v) { v->size += 1; return v->size - 1; }
struct Context {
    char pad[0x34];
    void *mutex;
    char pad2[0x10];
    Vector *vec;
};

extern "C" {
static void FUN_000bd6f0(...)
{
}
void FUN_002c76c8(void *, int, int);
void FUN_002c76b0(void *, int);
void *FUN_000104b0(int);
void *memcpy(void *, const void *, unsigned int);
void FUN_000c205c(Vector *, Node **, Tag);

void FUN_000bf720(Context *self, int param_2, int param_3, const Name6 *param_4, int param_5, const void *param_6) {
    FUN_000bd6f0(DAT_0037bc84, param_3);
    FUN_002c76c8(self->mutex, 1, 0);
    if (self->vec == 0) {
        self->vec = new Vector();
    }
    Node *node = new Node();
    node->param2 = param_2;
    node->param3 = param_3;
    node->name = *param_4;

    node->dataLen = param_5;
    if (param_5 > 0) {
        node->data = FUN_000104b0(param_5);
        memcpy(node->data, param_6, param_5);
    }

    Vector *vec = self->vec;
    if (vec->size < vec->capacity) {
        vec->data[Inc(vec)] = node;
    } else {
        FUN_000c205c(vec, &node, Tag());
    }
    FUN_002c76b0(self->mutex, 1);
}
}
