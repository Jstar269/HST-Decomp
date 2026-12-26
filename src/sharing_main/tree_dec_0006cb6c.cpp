/* HSTMATCH module=hstp_trans_main.prx start=0x0006cb6c end=0x0006cbe0 symbol=FUN_0006cb6c lang=c++ */
/* Clone of src/eboot/tree_dec_0006b584.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct TreeNode0006cb6c {
    TreeNode0006cb6c *left;
    TreeNode0006cb6c *right;
    unsigned parentAndColor;

    TreeNode0006cb6c *parent() const
    {
        return reinterpret_cast<TreeNode0006cb6c *>(parentAndColor & ~1u);
    }
};

struct TreeIterator0006cb6c {
    TreeNode0006cb6c *node;
};

extern "C" void FUN_0006cb6c(TreeIterator0006cb6c *iter)
{
    TreeNode0006cb6c *node = iter->node;
    TreeNode0006cb6c *child = node->left;
    if (child != 0) {
        while (child->right != 0) {
            child = child->right;
        }
        iter->node = child;
    } else {
        TreeNode0006cb6c *parent = node->parent();
        while (iter->node == parent->left) {
            iter->node = parent;
            node = parent;
            parent = node->parent();
        }
        iter->node = parent;
    }
}


