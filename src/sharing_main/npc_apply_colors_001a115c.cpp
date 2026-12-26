/* HSTMATCH module=hstp_trans_main.prx start=0x001a115c end=0x001a13b4 symbol=FUN_001a115c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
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
extern NpcTable *DAT_003eaa70;
extern NpcMap *DAT_003eaa88;
extern const char DAT_00388c78[];
void FUN_001a2d70(TreeIter *out, Tree *tree, const char **key);
void FUN_001a0c48(unsigned char *out, TargetObj *self, NpcEntry *npc, int a4, int a5);
void FUN_00058090(void *, int, Vec4 *, unsigned char);
}

static inline NpcEntry *FindNpc(const char *key)
{
    if (DAT_003eaa70 != 0) {
        TreeIter it;
        FUN_001a2d70(&it, &DAT_003eaa88->tree, &key);
        if (it.node != &DAT_003eaa88->tree.endNode) {
            return &DAT_003eaa70->entries[it.node->index];
        }
    }
    return 0;
}

static inline void ApplyNpc(TargetObj *self, NpcEntry *npc, Vec4 *vecs, int count, int a4, int a5)
{
    unsigned char ok = 0;
    FUN_001a0c48(&ok, self, npc, a4, a5);
    if (ok != 0) {
        bool flag = false;
        if (a5 != 0) {
            flag = (npc->unk7c == 2);
        }
        if (vecs != 0) {
            void *sub = self->unk58;
            if (sub != 0) {
                for (int i = 0; i < count; i++) {
                    FUN_00058090(sub, i, &vecs[i], flag);
                }
            }
        }
    }
}

extern "C" void FUN_001a115c(TargetObj *self, const char *name, Vec4 *vecs, int count, int a4, int a5)
{
    NpcEntry *npc = FindNpc(name);
    if (npc != 0) {
        ApplyNpc(self, npc, vecs, count, a4, a5);
    } else {
        npc = FindNpc(DAT_00388c78);
        if (npc != 0) {
            ApplyNpc(self, npc, vecs, count, a4, a5);
        }
    }
}
