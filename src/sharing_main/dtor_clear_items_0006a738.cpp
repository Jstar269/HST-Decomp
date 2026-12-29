/* HSTMATCH module=hstp_trans_main.prx start=0x0006a738 end=0x0006a894 symbol=__dt__7EmitterFv lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/dtor_clear_items_00069270.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the layers of the containers are those of hst/container_layers.h; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#pragma RTTI off
#include "hst/container_layers.h"

struct Item {
    virtual ~Item();
};

/* Node of the map of items by texture. */
struct ItemNode {
    ItemNode *left;
    ItemNode *right;
    ItemNode *parent;
    int key;
    Item *item;                  /* 0x10 */
};

struct ListNode {
    ListNode *prev;
    ListNode *next;
};

struct ListIt {
    ListNode *node;
};

struct Pool;
struct Manager {
    char unk00[0x10];
    Pool *pool;                  /* 0x10 the pool begins here */
};

extern "C" {
extern Manager *DAT_003daf68;
void FUN_000652ac(ItemNode **);                              /* next node */
void FUN_0006c25c(Pool **pool, void *model);                 /* give back to the pool */
void FUN_0006c85c(ListIt *, void *list, ListIt *, ListIt *); /* erase a range */
void FUN_0006cc84(void *map, int);                           /* destructor of the tree */
void FUN_00058384(void *model);
}

struct ItemTree {
    int size;
    ItemNode *root;
    ItemNode *unk08;
    ItemNode *first;             /* 0x0c */
    ItemNode *begin() { return first; }
    ItemNode *end() { return (ItemNode *)&root; }
    ~ItemTree() { FUN_0006cc84(this, 0); }
};

struct ParticleData {
    int size;
    ListNode head;
    ~ParticleData()
    {
        ListIt out;
        ListIt first;
        ListIt last;
        last.node = &head;
        first.node = head.next;
        FUN_0006c85c(&out, this, &first, &last);
    }
};

/* The table of Effect (vtable in front of the one of Emitter) has more entries than declared here; only the
   destructor is used in this file. */
struct Effect {
    virtual void unk08();        /* defined elsewhere, which keeps the vtable out of this file */
    virtual ~Effect() {}
    char unk04[0x14 - 4];
};

struct Emitter : Effect {
    void *model;                 /* 0x14 */
    char unk18[0x28 - 0x18];
    List<ParticleData> particles;      /* 0x28 */
    Map<ItemTree> items;               /* 0x34 */
    virtual void unk08();
    virtual ~Emitter();
};

Emitter::~Emitter()
{
    for (ItemNode *it = items.begin(); it != items.end(); FUN_000652ac(&it)) {
        if (it->item) {
            delete it->item;
            it->item = 0;
        }
    }
    if (model) {
        FUN_00058384(model);
        if (DAT_003daf68)
            FUN_0006c25c(&DAT_003daf68->pool, model);
        model = 0;
    }
}
