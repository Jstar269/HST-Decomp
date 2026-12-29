/* HSTMATCH module=EBOOT.BIN start=0x00111010 end=0x00111044 symbol=FUN_00111010 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/types.h"

struct NodeList;

typedef struct GateObj {
  char pad00[0x88];
  u8 busy;          /* 0x88 set while the list is drawn */
} GateObj;

extern GateObj *DAT_0034176c;
extern void FUN_001031e8(struct NodeList *self);

/* Draws the node list with the busy flag of the global object raised. */
void FUN_00111010(struct NodeList *self)
{
  DAT_0034176c->busy = 1;
  FUN_001031e8(self);
  DAT_0034176c->busy = 0;
}
