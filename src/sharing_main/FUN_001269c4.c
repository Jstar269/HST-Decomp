/* HSTMATCH module=hstp_trans_main.prx start=0x001269c4 end=0x00126b40 symbol=FUN_001269c4 lang=c99 */
/* Clone of src/eboot/FUN_0011b7f0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/tick_obj.h"

extern char DAT_003e47c8;

extern void FUN_0001ef14();
extern void FUN_00127f1c();

/* Counts down; at zero loads the current entry from the front of the owner's queue and pops it, then loads
   the next entry the same way (or clears its second word when the queue ran empty). With nothing queued it
   resets the object and clears a flag instead. */
void FUN_001269c4(TickObj *self)
{
  int n = self->countdown - 1;
  self->countdown = n;
  if (n >= 1) {
    return;
  }
  TickQueue *queue = (TickQueue *)&self->owner->deque2f8;
  if (queue->length != 0) {
    TickEntry *e = &queue->blocks[(queue->head + queue->first / TICK_BLOCK_ELEMS) % queue->capacity][queue->first % TICK_BLOCK_ELEMS];
    self->cur.kind = e->kind;
    self->cur.unk4 = e->unk4;
    self->cur.value = e->value;
    FUN_00127f1c(queue);
    if (queue->length != 0) {
      TickEntry *e2 = &queue->blocks[(queue->head + queue->first / TICK_BLOCK_ELEMS) % queue->capacity][queue->first % TICK_BLOCK_ELEMS];
      self->next.kind = e2->kind;
      self->next.unk4 = e2->unk4;
      self->next.value = e2->value;
      FUN_00127f1c(queue);
    }
    else {
      self->next.unk4 = 0;
    }
    self->countdown = TICK_COUNTDOWN_START;
  }
  else {
    FUN_0001ef14(self, 0);
    DAT_003e47c8 = 0;
  }
}
