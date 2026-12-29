/* HSTMATCH module=hstp_trans_main.prx start=0x00238d4c end=0x00238ddc symbol=FUN_00238d4c lang=c99 */
/* Clone of src/eboot/tree_lookup_002297d8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reconstructed sentinel ternaries and local array dimensions for 48-byte frame; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/tree_map.h"

extern void FUN_00238ddc(void *, const void *, const int *);
extern void FUN_00238e5c(void *, const void *, const int *);

/* Looks up a name key to get an id, then the (id, sub_key) pair; -1 at either miss. */
int FUN_00238d4c(TreePair *maps, int name_key, u32 sub_key)
{
    int key1 = name_key;
    int key2[2];
    TreeNode *it1[2];
    TreeNode *it2;

    FUN_00238ddc(it1, maps, &key1);
    int id = (it1[0] != (TreeNode *)&maps->names.root) ? it1[0]->value : -1;

    key2[0] = PAIR_KEY(id, sub_key);
    FUN_00238e5c(&it2, &maps->pairs, key2);
    return (it2 != (TreeNode *)&maps->pairs.root) ? it2->value : -1;
}
