/* HSTMATCH module=EBOOT.BIN start=0x0019494c end=0x00194ba4 symbol=FUN_0019494c lang=c++ */
/* Reconstruction by an AI agent: port of npc_apply_colors_001a115c.cpp from the other module, addresses taken from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
};

struct NpcEntry {
    char pad00[0x7c];
    unsigned char unk7c;
    char pad7d[0x9c - 0x7d];
};

struct NpcTable {
    int unk00;
    NpcEntry *entries;
};

struct TreeNode {
    char pad00[0x10];
    int index;
};

struct Tree {
    int unk00;
    TreeNode endNode;
};

struct NpcMap {
    char pad00[0x30];
    Tree tree;
};

struct TreeIter {
    TreeNode *node;
};

struct TargetObj {
    char pad00[0x58];
    void *unk58;
};

extern "C" {
extern NpcTable *DAT_00341730;
extern NpcMap *DAT_00341748;
extern const char DAT_002e159c[];
void FUN_00196478(TreeIter *out, Tree *tree, const char **key);
void FUN_00194438(unsigned char *out, TargetObj *self, NpcEntry *npc, int a4, int a5);
void FUN_0005743c(void *, int, Vec4 *, unsigned char);
}

static inline NpcEntry *FindNpc(const char *key)
{
    if (DAT_00341730 != 0) {
        TreeIter it;
        FUN_00196478(&it, &DAT_00341748->tree, &key);
        if (it.node != &DAT_00341748->tree.endNode) {
            return &DAT_00341730->entries[it.node->index];
        }
    }
    return 0;
}

static inline void ApplyNpc(TargetObj *self, NpcEntry *npc, Vec4 *vecs, int count, int a4, int a5)
{
    unsigned char ok = 0;
    FUN_00194438(&ok, self, npc, a4, a5);
    if (ok != 0) {
        bool flag = false;
        if (a5 != 0) {
            flag = (npc->unk7c == 2);
        }
        if (vecs != 0) {
            void *sub = self->unk58;
            if (sub != 0) {
                for (int i = 0; i < count; i++) {
                    FUN_0005743c(sub, i, &vecs[i], flag);
                }
            }
        }
    }
}

extern "C" void FUN_0019494c(TargetObj *self, const char *name, Vec4 *vecs, int count, int a4, int a5)
{
    NpcEntry *npc = FindNpc(name);
    if (npc != 0) {
        ApplyNpc(self, npc, vecs, count, a4, a5);
    } else {
        npc = FindNpc(DAT_002e159c);
        if (npc != 0) {
            ApplyNpc(self, npc, vecs, count, a4, a5);
        }
    }
}
