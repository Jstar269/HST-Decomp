/* HSTMATCH module=hstp_trans_main.prx start=0x000652ac end=0x00065320 symbol=FUN_000652ac lang=c++ */
/* Clone of src/eboot/tree_inc_000643e8.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of tree_dec_0006b584.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct TreeNode000652ac {
    TreeNode000652ac *left;
    TreeNode000652ac *right;
    unsigned parentAndColor;

    TreeNode000652ac *parent() const
    {
        return reinterpret_cast<TreeNode000652ac *>(parentAndColor & ~1u);
    }
};

struct TreeIterator000652ac {
    TreeNode000652ac *node;
};

extern "C" void FUN_000652ac(TreeIterator000652ac *iter)
{
    TreeNode000652ac *node = iter->node;
    TreeNode000652ac *child = node->right;
    if (child != 0) {
        while (child->left != 0) {
            child = child->left;
        }
        iter->node = child;
    } else {
        TreeNode000652ac *parent = node->parent();
        while (iter->node != parent->left) {
            iter->node = parent;
            node = parent;
            parent = node->parent();
        }
        iter->node = parent;
    }
}
