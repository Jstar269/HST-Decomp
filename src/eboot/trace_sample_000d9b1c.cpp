/* HSTMATCH module=EBOOT.BIN start=0x000d9b1c end=0x000d9c4c symbol=FUN_000d9b1c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct TriShort_000d9b1c {
    short x;
    short y;
    short z;
};
struct NodeA_000d9b1c {
    char pad[0x10];
    TriShort_000d9b1c *pts;
};
struct NodeB_000d9b1c {
    char pad[0x18];
    short idx;
};
struct IterA_000d9b1c {
    NodeA_000d9b1c *node;
    IterA_000d9b1c() {}
    IterA_000d9b1c(NodeA_000d9b1c *n) : node(n) {}
};
struct IterB_000d9b1c {
    NodeB_000d9b1c *node;
    IterB_000d9b1c() {}
    IterB_000d9b1c(NodeB_000d9b1c *n) : node(n) {}
};
struct TreeA_000d9b1c;
struct TreeB_000d9b1c;
extern "C" IterA_000d9b1c FUN_000d9d84(TreeA_000d9b1c *t, const short *key);
extern "C" IterB_000d9b1c FUN_000d9c4c(TreeB_000d9b1c *t, int key);
struct Comp {};
struct TreeA_000d9b1c {
    int f0;
    NodeA_000d9b1c end_node;
    NodeA_000d9b1c *find(const short &k, Comp) { return FUN_000d9d84(this, &k).node; }
};
struct TreeB_000d9b1c {
    int f0;
    NodeB_000d9b1c end_node;
    NodeB_000d9b1c *find(int k, Comp) { return FUN_000d9c4c(this, k).node; }
};
struct Vec3_000d9b1c {
    float x;
    float y;
    float z;
};

extern "C" TreeA_000d9b1c DAT_00338b34;
extern "C" TreeB_000d9b1c DAT_00338b18;

extern "C" int FUN_000d9b1c(Vec3_000d9b1c *out, short id, int key2)
{
    NodeA_000d9b1c *nodeA = DAT_00338b34.find(id, Comp());
    if (nodeA != &DAT_00338b34.end_node) {
        NodeB_000d9b1c *nodeB = DAT_00338b18.find(key2, Comp());
        if (nodeB != &DAT_00338b18.end_node) {
            TriShort_000d9b1c *p = &nodeA->pts[nodeB->idx];
            short x = p->x;
            short y = p->y;
            short z = p->z;
            bool valid = !(x == 0x7fff && y == 0x7fff && z == 0x7fff);
            if (valid) {
                out->x = (float)x * 0.1f;
                out->y = (float)y * 0.1f;
                out->z = (float)z * 0.1f;
                return 1;
            }
        }
    }
    return 0;
}
