/* HSTMATCH module=EBOOT.BIN start=0x0006c500 end=0x0006c724 symbol=FUN_0006c500 lang=c++ */
/* Clone of src/eboot/tree_destroy_00196720.cpp (hstclone.py tag c29): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
/* Tree teardown: free the left and right subtrees, then the node. Retail is a recursive member whose
   recursion was inlined two levels deep: at the first inlined level the allocator accessors stay out of
   line (0x196954 value allocator = this, 0x19694c node allocator = this+4) with their results unused, at
   the second the value destroy (0x66efc, empty) and node deallocate (0x196944) are calls too and deeper
   subtrees recurse through this function. Written here with the levels unrolled. Names provisional. */
struct Value_0006c500 { int v; };
struct Node_0006c500 { Node_0006c500 *left; Node_0006c500 *right; Node_0006c500 *parent; Value_0006c500 value; };
struct Tree_0006c500;
extern "C" {
void FUN_0006c734(void *alloc, Value_0006c500 *p);
void FUN_0006c724(void *alloc, Node_0006c500 *p, unsigned n);
void *FUN_0006c72c(Tree_0006c500 *t);
void *FUN_0006c73c(Tree_0006c500 *t);
void FUN_0006c500(Tree_0006c500 *t, Node_0006c500 *n);
}
inline void Destroy2_0006c500(Tree_0006c500 *t, Node_0006c500 *n)
{
    if (n->left)
        FUN_0006c500(t, n->left);
    if (n->right)
        FUN_0006c500(t, n->right);
    FUN_0006c734(FUN_0006c73c(t), &n->value);
    FUN_0006c724(FUN_0006c72c(t), n, 1);
}
inline void Destroy1_0006c500(Tree_0006c500 *t, Node_0006c500 *n)
{
    if (n->left)
        Destroy2_0006c500(t, n->left);
    if (n->right)
        Destroy2_0006c500(t, n->right);
    FUN_0006c73c(t);
    FUN_0006c72c(t);
    delete n;
}
extern "C" void FUN_0006c500(Tree_0006c500 *t, Node_0006c500 *n)
{
    if (n->left)
        Destroy1_0006c500(t, n->left);
    if (n->right)
        Destroy1_0006c500(t, n->right);
    delete n;
}
