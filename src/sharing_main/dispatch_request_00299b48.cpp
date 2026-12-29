/* HSTMATCH module=hstp_trans_main.prx start=0x00299b48 end=0x00299ba4 symbol=FUN_00299b48 lang=c++ */
/* Clone of src/eboot/dispatch_request_00288414.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reconstructed Request struct layout with aligned(16) and float parameter; readability pass; exact match verified; names and types await human review. */
#include "hst/mode_obj.h"

/* Frame of the queue call: list position, out-iterator slot and the queued record (tag, count, f, value). */
struct Request {
  QueueNode *pos;
  char result[4];
  int tag;
  int count;
  float f;
  int value;
} __attribute__((aligned(16)));

enum { REQUEST_TAG_QUEUED = 0x4e };

extern "C" void *DAT_003f344c;
extern "C" void FUN_001d62ec(void *);
extern "C" void FUN_0029ace0(char *, RequestList *, QueueNode **, int *);

/* count < 1: call FUN_001d62ec on the global; otherwise queue a record. */
extern "C" void FUN_00299b48(QueueObj *self, int value, int count, float f)
{
  struct Request request;
  if (count < 1) {
    FUN_001d62ec(DAT_003f344c);
  } else {
    request.tag = REQUEST_TAG_QUEUED;
    request.value = value;
    request.count = count;
    request.f = f;
    request.pos = &self->queue.sentinel;
    FUN_0029ace0(request.result, &self->queue, &request.pos, &request.tag);
  }
}
