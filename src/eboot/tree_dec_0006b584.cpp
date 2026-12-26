/* HSTMATCH module=EBOOT.BIN start=0x0006b584 end=0x0006b5f8 symbol=FUN_0006b584 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct TreeNode0006b584 {
    TreeNode0006b584 *left;
    TreeNode0006b584 *right;
    unsigned parentAndColor;

    TreeNode0006b584 *parent() const
    {
        return reinterpret_cast<TreeNode0006b584 *>(parentAndColor & ~1u);
    }
};

struct TreeIterator0006b584 {
    TreeNode0006b584 *node;
};

extern "C" void FUN_0006b584(TreeIterator0006b584 *iter)
{
    TreeNode0006b584 *node = iter->node;
    TreeNode0006b584 *child = node->left;
    if (child != 0) {
        while (child->right != 0) {
            child = child->right;
        }
        iter->node = child;
    } else {
        TreeNode0006b584 *parent = node->parent();
        while (iter->node == parent->left) {
            iter->node = parent;
            node = parent;
            parent = node->parent();
        }
        iter->node = parent;
    }
}


