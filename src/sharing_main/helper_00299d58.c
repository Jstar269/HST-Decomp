/* HSTMATCH module=hstp_trans_main.prx start=0x00299d58 end=0x00299db0 symbol=FUN_00299d58 lang=c99 */
/* Clone of src/eboot/helper_00288624.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the request is the record of hst/request_queue.h, as in the sibling helper_wrapper_002878cc; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/request_queue.h"

extern void FUN_001dae00(int);
extern int DAT_003f344c;
extern u32 FUN_0029ace0(int *, void *, void *, void *);

enum { REQ_TYPE_23 = 0x23 }; /* request kind, named by its hex value */

/* Local frame of the queued call: the list position, the insert result and the request record. */
struct QueueCall {
  DListLinks *sentinel;
  int result;
  RequestRec rec;
};

/* With a count below 1 run the action at once on the global; otherwise queue a request carrying value and count. */
void FUN_00299d58(RequestOwner *self,u32 value,int count)
{
  struct QueueCall call;

  if (count < 1) {
    FUN_001dae00(DAT_003f344c);
  }
  else {
    call.rec.type = REQ_TYPE_23;
    call.rec.arg8 = value;
    call.rec.count = count;
    call.sentinel = &self->queue.sentinel;
    FUN_0029ace0(&call.result,&self->queue,&call.sentinel,&call.rec);
  }
}
