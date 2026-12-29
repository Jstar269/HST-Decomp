/* HSTMATCH module=hstp_trans_main.prx start=0x00209f3c end=0x00209fb8 symbol=FUN_00209f3c lang=c99 */
/* Clone of src/eboot/append_unique_entry_001fb824.c (hstclone.py tag u6cr4s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the queue is the parameter, and its keys are indexed in place of a walking pointer; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: recovered the 20-entry key/value/count record layout and index-first table access; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { QUEUE_CAPACITY = 20 };

/* Key and value queue inside a larger object. */
typedef struct QueueView {
  char pad00[0x3c];
  int keys[QUEUE_CAPACITY];     /* 0x3c */
  u32 values[QUEUE_CAPACITY];   /* 0x8c */
  int count;                    /* 0xdc entries in use */
} QueueView;

/* Appends (key, value) unless the key is already present or the queue is full. */
void FUN_00209f3c(QueueView *queue, int key, u32 value)
{
  bool found = false;
  int i;

  for (i = 0; i < QUEUE_CAPACITY; i++) {
    if (queue->keys[i] == key) {
      found = true;
      break;
    }
  }
  if (!found) {
    i = queue->count;
    if (i < 0) return;
    if (i < QUEUE_CAPACITY) {
      queue->keys[i] = key;
      queue->values[queue->count] = value;
      queue->count = queue->count + 1;
    }
  }
}
