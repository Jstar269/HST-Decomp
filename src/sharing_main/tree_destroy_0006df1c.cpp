/* HSTMATCH module=hstp_trans_main.prx start=0x0006df1c end=0x0006e1e8 symbol=FUN_0006df1c lang=c++ */
/* Clone of src/eboot/tree_destroy_0006c934.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): the members have destructors, the classes over the tree and the vector give the null tests; two levels of the recursion are written out as Destroy1 and Destroy2, as in tree_destroy_000d71a8.cpp; exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* The tree at 0x6b96c; the classes over it have no destructor of their own. */
struct CountTree {
    int unk00[2];
    ~CountTree();
};
struct CountLayer4 : CountTree {};
struct CountLayer3 : CountLayer4 {};
struct CountLayer2 : CountLayer3 {};
struct CountLayer1 : CountLayer2 {};

struct ByteVec;
extern "C" void FUN_0006e1f8(ByteVec *v, int n);
extern "C" void *FUN_0006e1f0(ByteVec *v);
extern "C" void *FUN_0006e1e8(ByteVec *v);
/* A vector: gives its memory back. */
struct ByteVec {
    char *data;
    int size;
    int capacity;
    ~ByteVec()
    {
        FUN_0006e1f8(this, size);
        if (data != 0) {
            FUN_0006e1f0(this);
            char *old = data;
            FUN_0006e1e8(this);
            operator delete(old);
        }
    }
};
struct VecLayer2 : ByteVec {};
struct VecLayer1 : VecLayer2 {};
struct Second { int unk00, unk04; VecLayer1 bytes; CountLayer1 counts; };
struct Value { int key; Second second; };
struct Node { Node *left; Node *right; Node *parent; Value value; };
struct Tree;
extern "C" {
void *FUN_0006e23c(Tree *tree);
void FUN_0006e218(void *a, Value *p);
void *FUN_0006e210(Tree *tree);
void FUN_0006e208(void *a, Node *p, unsigned n);
void FUN_00069ea8(Value *p, int flags);
void FUN_0006df1c(Tree *tree, Node *node);
}
static inline void Destroy2(Tree *tree, Node *node)
{
    if (node->left)
        FUN_0006df1c(tree, node->left);
    if (node->right)
        FUN_0006df1c(tree, node->right);
    FUN_0006e218(FUN_0006e23c(tree), &node->value);
    FUN_0006e208(FUN_0006e210(tree), node, 1);
}
static inline void Destroy1(Tree *tree, Node *node)
{
    if (node->left)
        Destroy2(tree, node->left);
    if (node->right)
        Destroy2(tree, node->right);
    FUN_0006e23c(tree);
    FUN_00069ea8(&node->value, -1);
    FUN_0006e210(tree);
    operator delete(node);
}
extern "C" void FUN_0006df1c(Tree *tree, Node *node)
{
    if (node->left)
        Destroy1(tree, node->left);
    if (node->right)
        Destroy1(tree, node->right);
    node->value.~Value();
    operator delete(node);
}
