/* HSTMATCH module=hstp_trans_main.prx start=0x00238a68 end=0x00238b68 symbol=FUN_00238a68 lang=c99 */
/* Clone of src/eboot/map_lookup_entry_002294f4.c (hstclone.py tag u6fr1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the map node and the text bank have their types, and the bank lookup is the shared TextGet; exact match verified; names and types await human review. */
#include "hst/tree_map.h"
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

extern void FUN_00238ddc(void *out, void *map, void *key);

/* Finds the group id for key_val in the name tree, then returns string index of that group in the bank. */
const char *FUN_00238a68(TreeMap *map, TextBank *bank, int key_val, int index)
{
  int key = key_val;
  TreeNode *it[2];

  FUN_00238ddc(it, map, &key);
  int id = (it[0] != (TreeNode *)&map->root) ? it[0]->value : -1;
  if (bank != 0 && id >= 0) {
    return TextGet(bank, id, index);
  }
  return 0;
}
