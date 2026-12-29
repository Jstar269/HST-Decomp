/* HSTMATCH module=EBOOT.BIN start=0x00193024 end=0x001930a8 symbol=FUN_00193024 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): return null directly for a missing challenge table or name and index the typed records, and by an AI agent (Claude Code, claude-opus-5-6): nest the lookup under the loaded test; exact match verified; names and types await human review. */
#include "hst/challenge_tables.h"

extern ChallengeTableBig *DAT_00341730;
extern ChallengeIndex *DAT_00341748;
extern void FUN_00196478(TreeNode **, TreeMap *, const char **);

/* Finds the record with the given name through the name index; 0 when the table is not loaded or the name is unknown. */
ChallengeRecBig *FUN_00193024(const char *name)
{
  TreeNode *node;
  const char *key;

  key = name;
  if (DAT_00341730 != 0) {
    FUN_00196478(&node, &DAT_00341748->unk30, &key);
    if (node != (TreeNode *)&DAT_00341748->unk30.root) {
      return DAT_00341730->records + node->value;
    }
  }
  return 0;
}
