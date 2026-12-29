/* HSTMATCH module=EBOOT.BIN start=0x00193118 end=0x0019319c symbol=FUN_00193118 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): return null directly for a missing challenge table or name and index the typed records, and by an AI agent (Claude Code, claude-opus-5-6): nest the lookup under the loaded test; exact match verified; names and types await human review. */
#include "hst/challenge_tables.h"

extern ChallengeTableSmall *DAT_00341734;
extern ChallengeIndex *DAT_00341748;
extern void FUN_00196478(TreeNode **, TreeMap *, const char **);

/* Finds the record with the given name through the name index; 0 when the table is not loaded or the name is unknown. */
ChallengeRecSmall *FUN_00193118(const char *name)
{
  TreeNode *node;
  const char *key;

  key = name;
  if (DAT_00341734 != 0) {
    FUN_00196478(&node, &DAT_00341748->match, &key);
    if (node != (TreeNode *)&DAT_00341748->match.root) {
      return DAT_00341734->records + node->value;
    }
  }
  return 0;
}
