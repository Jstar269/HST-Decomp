/* HSTMATCH module=hstp_trans_main.prx start=0x002389e4 end=0x00238a68 symbol=FUN_002389e4 lang=c99 */
/* Clone of src/eboot/lookup_table_value_00229470.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reversed the sentinel conditional and indexed through a typed int pointer; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/tree_map.h"
#include "hst/text_bank_lookup.h"

extern void FUN_00238ddc();

/* Looks up key in the name tree and returns the string count of the matching text group, or 0. */
u32 FUN_002389e4(TreeMap *map,TextBank *bank,u32 key)
{
  int id;
  u32 search_key;
  TreeNode *found [2];
  
  search_key = key;
  FUN_00238ddc(found,map,&search_key);
  id = (found[0] != (TreeNode *)&map->root) ? found[0]->value : -1;
  if ((bank != 0) && (id >= 0)) {
    TextGroup *groups = bank->groups;
    return groups[id].count;
  }
  return 0;
}
