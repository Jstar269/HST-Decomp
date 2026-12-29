/* HSTMATCH module=hstp_trans_main.prx start=0x0019f9c8 end=0x0019fb6c symbol=FUN_0019f9c8 lang=c99 */
/* Clone of src/eboot/lookup_pair_001931b8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/challenge_tables.h"

/* Challenge entry; each of its two references names a record in another table. */
typedef struct ChallengeEntry {
    char pad00[0x33];
    u8 ref_a;           /* 0x33 CHALLENGE_REF_* */
    u8 ref_b;           /* 0x34 CHALLENGE_REF_* */
    char pad35[9];
    char name_a[0x10];  /* 0x3e name of the record ref_a refers to */
    char name_b[0x10];  /* 0x4e name of the record ref_b refers to */
} ChallengeEntry;

extern ChallengeTableBig *DAT_003eaa70;
extern ChallengeIndex *DAT_003eaa88;
extern ChallengeRecBig *FUN_0019fb74(const char *);
extern void FUN_001a2d70(TreeNode **, TreeMap *, const char **);

/* Record of the first table with this name, or 0. */
static inline ChallengeRecBig *LookupVal(const char *key)
{
    TreeNode *it;
    if (DAT_003eaa70 != 0) {
        FUN_001a2d70(&it, &DAT_003eaa88->unk30, &key);
        if (it != (TreeNode *)&DAT_003eaa88->unk30.root) {
            return DAT_003eaa70->records + it->value;
        }
    }
    return 0;
}

/* Resolves the entry's two references into record pointers; either output may be 0 to skip it. */
void FUN_0019f9c8(ChallengeRecBig **out_a, ChallengeRecBig **out_b, const ChallengeEntry *entry)
{
    if (entry == 0) return;
    if (out_a != 0) {
        switch (entry->ref_a) {
        default:
            *out_a = 0;
            break;
        case CHALLENGE_REF_TABLE_A:
            *out_a = LookupVal(entry->name_a);
            break;
        case CHALLENGE_REF_VSPC:
            *out_a = FUN_0019fb74(entry->name_a);
            break;
        }
    }
    if (out_b == 0) return;
    switch (entry->ref_b) {
    default:
        *out_b = 0;
        break;
    case CHALLENGE_REF_TABLE_A:
        *out_b = LookupVal(entry->name_b);
        break;
    case CHALLENGE_REF_VSPC:
        *out_b = FUN_0019fb74(entry->name_b);
        break;
    }
}
