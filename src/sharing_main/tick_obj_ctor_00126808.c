/* HSTMATCH module=hstp_trans_main.prx start=0x00126808 end=0x001269c4 symbol=FUN_00126808 lang=c99 */
/* Reconstruction by an AI agent: port of tick_obj_ctor_0011b634.c from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/tick_obj.h"

struct TickObjBase {
  void *vtable;
};

extern char DAT_003e47c8;
extern TickObj *DAT_003e47cc;
extern char DAT_003b1290;

extern void FUN_0001ec44(TickObj *);
extern void FUN_0001ef14(TickObj *, int);
extern void FUN_0001ef34(DequeOwner *, TickObj *);
extern void FUN_0005b6bc(char *);
extern void FUN_00127f1c(TickQueue *);

TickObj *FUN_00126808(TickObj *self, DequeOwner *owner)
{
  FUN_0001ec44(self);
  ((struct TickObjBase *)self)->vtable = &DAT_003b1290;
  self->owner = owner;
  FUN_0005b6bc(self->pad40);
  self->unkc8 = 0;
  FUN_0001ef34(owner, self);
  DAT_003e47c8 = 1;
  DAT_003e47cc = self;
  self->countdown = 0;
  TickQueue *queue = (TickQueue *)&owner->deque2f8;
  if (queue->length == 0) {
    FUN_0001ef14(self, 0);
    DAT_003e47c8 = 0;
  } else {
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
    } else {
      self->next.unk4 = 0;
    }
    self->countdown = TICK_COUNTDOWN_START;
  }
  return self;
}
