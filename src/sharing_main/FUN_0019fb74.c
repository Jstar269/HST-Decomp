/* HSTMATCH module=hstp_trans_main.prx start=0x0019fb74 end=0x0019fbf8 symbol=FUN_0019fb74 lang=c99 */
/* Clone of src/eboot/FUN_00193364.c (hstclone.py tag u3r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): return null directly for a missing challenge table or name and index the typed records, and by an AI agent (Claude Code, claude-opus-5-6): nest the lookup under the loaded test; exact match verified; names and types await human review. */
#include "hst/challenge_tables.h"

extern ChallengeTableBig *DAT_003eaa7c;
extern ChallengeIndex *DAT_003eaa88;
extern void FUN_001a2d70(TreeNode **, TreeMap *, const char **);

/* Finds the record with the given name through the name index; 0 when the table is not loaded or the name is unknown. */
ChallengeRecBig *FUN_0019fb74(const char *name)
{
  TreeNode *node;
  const char *key;

  key = name;
  if (DAT_003eaa7c != 0) {
    FUN_001a2d70(&node, &DAT_003eaa88->vspc, &key);
    if (node != (TreeNode *)&DAT_003eaa88->vspc.root) {
      return DAT_003eaa7c->records + node->value;
    }
  }
  return 0;
}
