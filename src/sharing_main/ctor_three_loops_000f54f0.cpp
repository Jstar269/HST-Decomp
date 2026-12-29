/* HSTMATCH module=hstp_trans_main.prx start=0x000f54f0 end=0x000f5660 symbol=FUN_000f54f0 lang=c++ */
/* Clone of src/eboot/ctor_three_loops_000efe28.cpp (hstclone.py tag c21sn1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"
extern int DAT_003b0ba0;
extern int DAT_0037e158;
extern int DAT_0037e08c[];
struct Entry;
extern Entry DAT_0037e0f0[];
extern int DAT_0037e150[];
extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" int FUN_00109304(void *, int, int);
struct Node;
extern "C" Node *FUN_00108124(int, int);
extern "C" void FUN_000f59e4(void *);

class Iface {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void hit(int x);
};

struct Entry {
    int slot_index;  /* index into Self::slots */
    int id;
    int out;
};

struct Node {
    char pad00[0x20];
    Iface *target;
    int unk24;
};

struct Self {
    void *vt;
    char pad[0x54];
    PANE_LIST(int, slots, 3);
    PANE_LIST(Node *, nodes, 8);
    PANE_LIST(Iface *, targets, 2);
    int unk8c;
    int unk90;
    int unk94;
};

extern "C" Self *FUN_000f54f0(Self *self) {
    FUN_0010873c(self);
    self->vt = &DAT_003b0ba0;
    FUN_00109a44(self, &DAT_0037e158, 0);
    FUN_00108e6c(self, 3000.0f);
    FUN_001090f4(self, -304);
    /* Create one object per slot kind. */
    for (int i = 0; i < 3; i++) {
        self->slots[i] = FUN_00109304(self, DAT_0037e08c[i], 0);
    }
    /* Look up the eight nodes from the slot objects. */
    for (int i = 0; i < 8; i++) {
        Entry *entry = &DAT_0037e0f0[i];
        int layer = entry->slot_index;
        Node *node = FUN_00108124(self->slots[layer], entry->id);
        self->nodes[i] = node;
        entry->out = node->unk24;
    }
    /* Pick the two target handles and notify them. */
    for (int i = 0; i < 2; i++) {
        int node = DAT_0037e150[i];
        self->targets[i] = self->nodes[node]->target;
        self->targets[i]->hit(-16);
    }
    FUN_000f59e4(self);
    self->unk8c = 0;
    self->unk90 = 0;
    self->unk94 = 0x3f800000;  /* 1.0f */
    return self;
}
