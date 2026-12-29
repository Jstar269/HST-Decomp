/* HSTMATCH module=hstp_trans_main.prx start=0x00125ed0 end=0x00126050 symbol=FUN_00125ed0 lang=c99 */
/* Clone of src/eboot/FUN_0011acfc.c (hstclone.py tag ds1018ar1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the embedded block queue and 12-byte entry pointers; exact match verified; names and types await human review. */
#include "hst/game.h"

#include "hst/types.h"

#define ELEMS_PER_BLOCK 0x2a  /* queue elements per block */

extern char DAT_003e47c0;
extern int DAT_00380b84;

extern void FUN_0001ef14();
extern void FUN_00127b6c();

typedef struct Self {
  char pad0[0x3c];
  TaskQueueOwner *owner;      /* 0x3c */
  char pad1[0x70];
  int kind;         /* 0xb0 */
  int amount;       /* 0xb4 */
  float param;      /* 0xb8 */
  int kind2;        /* 0xbc */
  int amount2;      /* 0xc0 */
  float param2;     /* 0xc4 */
  char pad2[4];
  int count;        /* 0xcc */
} Self;

/* Counts down; at zero loads the next two queued entries into the task, or ends the task when the queue is empty. */
void FUN_00125ed0(Self *self)
{
  int n = self->count - 1;
  self->count = n;
  if (n >= 1) {
    return;
  }
  TaskEntryQueue *q = &self->owner->queue;
  if (q->size != 0) {
    TaskEntry *first = q->map[(q->map_start + q->start / ELEMS_PER_BLOCK) % q->map_cap] + (q->start % ELEMS_PER_BLOCK);
    self->kind = first->kind;
    self->amount = first->amount;
    self->param = first->param;
    FUN_00127b6c(q);
    if (q->size != 0) {
      TaskEntry *second = q->map[(q->map_start + q->start / ELEMS_PER_BLOCK) % q->map_cap] + (q->start % ELEMS_PER_BLOCK);
      self->kind2 = second->kind;
      self->amount2 = second->amount;
      self->param2 = second->param;
      FUN_00127b6c(q);
    }
    else {
      self->amount2 = 0;
    }
    self->count = DAT_00380b84;
  }
  else {
    FUN_0001ef14(self, 0);
    DAT_003e47c0 = 0;
  }
}
