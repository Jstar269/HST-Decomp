/* HSTMATCH module=EBOOT.BIN start=0x000efe28 end=0x000eff98 symbol=FUN_000efe28 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"
extern int DAT_003078d4;
extern int DAT_002d7380;
extern int DAT_002d72b4[];
struct Entry;
extern Entry DAT_002d7318[];
extern int DAT_002d7378[];
extern "C" void FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, void *, int);
extern "C" void FUN_00103540(void *, float);
extern "C" void FUN_001037c8(void *, int);
extern "C" int FUN_001039d8(void *, int, int);
struct Node;
extern "C" Node *FUN_001026b8(int, int);
extern "C" void FUN_000f031c(void *);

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

extern "C" Self *FUN_000efe28(Self *self) {
    FUN_00102e38(self);
    self->vt = &DAT_003078d4;
    FUN_00104118(self, &DAT_002d7380, 0);
    FUN_00103540(self, 3000.0f);
    FUN_001037c8(self, -304);
    /* Create one object per slot kind. */
    for (int i = 0; i < 3; i++) {
        self->slots[i] = FUN_001039d8(self, DAT_002d72b4[i], 0);
    }
    /* Look up the eight nodes from the slot objects. */
    for (int i = 0; i < 8; i++) {
        Entry *entry = &DAT_002d7318[i];
        int layer = entry->slot_index;
        Node *node = FUN_001026b8(self->slots[layer], entry->id);
        self->nodes[i] = node;
        entry->out = node->unk24;
    }
    /* Pick the two target handles and notify them. */
    for (int i = 0; i < 2; i++) {
        int node = DAT_002d7378[i];
        self->targets[i] = self->nodes[node]->target;
        self->targets[i]->hit(-16);
    }
    FUN_000f031c(self);
    self->unk8c = 0;
    self->unk90 = 0;
    self->unk94 = 0x3f800000;  /* 1.0f */
    return self;
}
