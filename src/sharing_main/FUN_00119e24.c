/* HSTMATCH module=hstp_trans_main.prx start=0x00119e24 end=0x00119e58 symbol=FUN_00119e24 lang=c99 */
/* Clone of src/eboot/FUN_00111010.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/types.h"

struct NodeList;

typedef struct GateObj {
  char pad00[0x88];
  u8 busy;          /* 0x88 set while the list is drawn */
} GateObj;

extern GateObj *DAT_003eaaac;
extern void FUN_00108aec(struct NodeList *self);

/* Draws the node list with the busy flag of the global object raised. */
void FUN_00119e24(struct NodeList *self)
{
  DAT_003eaaac->busy = 1;
  FUN_00108aec(self);
  DAT_003eaaac->busy = 0;
}
