/* HSTMATCH module=EBOOT.BIN start=0x000643e8 end=0x0006445c symbol=FUN_000643e8 lang=c++ */
/* Reconstruction by an AI agent: port of tree_dec_0006b584.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct TreeNode000643e8 {
    TreeNode000643e8 *left;
    TreeNode000643e8 *right;
    unsigned parentAndColor;

    TreeNode000643e8 *parent() const
    {
        return reinterpret_cast<TreeNode000643e8 *>(parentAndColor & ~1u);
    }
};

struct TreeIterator000643e8 {
    TreeNode000643e8 *node;
};

extern "C" void FUN_000643e8(TreeIterator000643e8 *iter)
{
    TreeNode000643e8 *node = iter->node;
    TreeNode000643e8 *child = node->right;
    if (child != 0) {
        while (child->left != 0) {
            child = child->left;
        }
        iter->node = child;
    } else {
        TreeNode000643e8 *parent = node->parent();
        while (iter->node != parent->left) {
            iter->node = parent;
            node = parent;
            parent = node->parent();
        }
        iter->node = parent;
    }
}
