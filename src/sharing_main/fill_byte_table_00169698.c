/* HSTMATCH module=hstp_trans_main.prx start=0x00169698 end=0x00169714 symbol=FUN_00169698 lang=c99 */
/* Clone of src/eboot/fill_byte_table_0015d0f0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: indexed the global destination array instead of walking a local output pointer; readability pass; exact match verified; names and types await human review. */
#include "hst/profile_data.h"

#define TABLE_SIZE 256 /* entries in the flag table */

typedef struct Entry {
  char pad00[0x20];
  int first;  /* 0x20 first profile counter of the entry */
} Entry;

extern unsigned char DAT_003ea34c[];
extern ProfileData *DAT_003e9740;
extern Entry *FUN_00169290(unsigned int, int);

/* Refills the flag table from the profile counters of the entry (0 where an index has no entry). */
void FUN_00169698(unsigned int owner) {
  int i = 0;
  do {
    Entry *entry = FUN_00169290(owner, i);
    if (entry != 0) {
      DAT_003ea34c[i] = DAT_003e9740->counts[i + entry->first];
    } else {
      DAT_003ea34c[i] = 0;
    }
    ++i;
  } while (i < TABLE_SIZE);
}
