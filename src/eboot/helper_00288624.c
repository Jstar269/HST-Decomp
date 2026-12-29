/* HSTMATCH module=EBOOT.BIN start=0x00288624 end=0x0028867c symbol=FUN_00288624 lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the request is the record of hst/request_queue.h, as in the sibling helper_wrapper_002878cc; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/request_queue.h"

extern void FUN_001cc6cc(int);
extern int DAT_0034a114;
extern u32 FUN_00289544(int *, void *, void *, void *);

enum { REQ_TYPE_23 = 0x23 }; /* request kind, named by its hex value */

/* Local frame of the queued call: the list position, the insert result and the request record. */
struct QueueCall {
  DListLinks *sentinel;
  int result;
  RequestRec rec;
};

/* With a count below 1 run the action at once on the global; otherwise queue a request carrying value and count. */
void FUN_00288624(RequestOwner *self,u32 value,int count)
{
  struct QueueCall call;

  if (count < 1) {
    FUN_001cc6cc(DAT_0034a114);
  }
  else {
    call.rec.type = REQ_TYPE_23;
    call.rec.arg8 = value;
    call.rec.count = count;
    call.sentinel = &self->queue.sentinel;
    FUN_00289544(&call.result,&self->queue,&call.sentinel,&call.rec);
  }
}
