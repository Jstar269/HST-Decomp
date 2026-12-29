/* HSTMATCH module=hstp_trans_main.prx start=0x001a0920 end=0x001a0b58 symbol=FUN_001a0920 lang=c99 */
/* Clone of src/eboot/global_cleanup_00194110.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0c) corrected by an AI agent: the delete calls (0xa00) take the tested global as argument (Ghidra dropped it); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/challenge_tables.h"

/* Bytes in front of a new[] block (element count cookie). */
#define ARRAY_COOKIE_SIZE 0x10

/* Table of 0x70-byte records: a count, then the array. */
typedef struct StampTableView {
  int count;     /* 0x00 */
  void *records; /* 0x04 */
} StampTableView;

extern ChallengeTableBig * DAT_003eaa70;
extern ChallengeTableSmall * DAT_003eaa74;
extern StampTableView * DAT_003eaa78;
extern ChallengeTableBig * DAT_003eaa7c;
extern ChallengeTableSmall * DAT_003eaa80;
extern ChallengeIndex * DAT_003eaa88;
extern void FUN_000009e4();
extern void FUN_00000a00(void *);
extern int FUN_0019ff00();

/* `delete[]` on a record array: the null test is the operator's own. */
static inline void DeleteRecords(char *records)
{
  if (records != 0) {
    FUN_000009e4(records - ARRAY_COOKIE_SIZE);
  }
}

/* `delete` on the name index, with its destructor. */
static inline void DeleteIndex(ChallengeIndex *index)
{
  if (index != 0) {
    FUN_0019ff00(&index->vspc,0xffffffff);
    FUN_0019ff00(&index->unk30,0xffffffff);
    FUN_0019ff00(&index->exhibition,0xffffffff);
    FUN_0019ff00(&index->match,0xffffffff);
    FUN_0019ff00(&index->stamp,0xffffffff);
    FUN_00000a00(index);
  }
}

/* Free the five loaded challenge tables and the name index built over them. */
void FUN_001a0920(void)
{
  char *records;
  
  if (DAT_003eaa70 != 0) {
    records = (char *)DAT_003eaa70->records;
    if (records != 0) {
      DeleteRecords(records);
      DAT_003eaa70->records = 0;
    }
    if (DAT_003eaa70 != 0) {
      FUN_00000a00(DAT_003eaa70);
      DAT_003eaa70 = 0;
    }
  }
  if (DAT_003eaa7c != 0) {
    records = (char *)DAT_003eaa7c->records;
    if (records != 0) {
      DeleteRecords(records);
      DAT_003eaa7c->records = 0;
    }
    if (DAT_003eaa7c != 0) {
      FUN_00000a00(DAT_003eaa7c);
      DAT_003eaa7c = 0;
    }
  }
  if (DAT_003eaa74 != 0) {
    records = (char *)DAT_003eaa74->records;
    if (records != 0) {
      DeleteRecords(records);
      DAT_003eaa74->records = 0;
    }
    if (DAT_003eaa74 != 0) {
      FUN_00000a00(DAT_003eaa74);
      DAT_003eaa74 = 0;
    }
  }
  if (DAT_003eaa78 != 0) {
    records = (char *)DAT_003eaa78->records;
    if (records != 0) {
      DeleteRecords(records);
      DAT_003eaa78->records = 0;
    }
    if (DAT_003eaa78 != 0) {
      FUN_00000a00(DAT_003eaa78);
      DAT_003eaa78 = 0;
    }
  }
  if (DAT_003eaa80 != 0) {
    records = (char *)DAT_003eaa80->records;
    if (records != 0) {
      DeleteRecords(records);
      DAT_003eaa80->records = 0;
    }
    if (DAT_003eaa80 != 0) {
      FUN_00000a00(DAT_003eaa80);
      DAT_003eaa80 = 0;
    }
  }
  if (DAT_003eaa88 != 0) {
    DeleteIndex(DAT_003eaa88);
    DAT_003eaa88 = 0;
  }
}
