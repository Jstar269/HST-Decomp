/* HSTMATCH module=EBOOT.BIN start=0x001b8bfc end=0x001b8c54 symbol=FUN_001b8bfc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the list object and its embedded list come from the shared header, without casts through int; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/state_obj.h"

extern void FUN_001b94f8(void *out, void *list, int *first, char **last);
extern void FUN_001b9708(StateList *list);

/* Constructs the list object: clears the list and the flag and sets the first state, 9. */
ListObj *FUN_001b8bfc(ListObj *self)
{
  int out;
  int first;
  char *last;

  FUN_001b9708(&self->list);
  self->unk0c = 0;
  last = self->list.head;
  first = self->list.tail;
  FUN_001b94f8(&out, &self->list, &first, &last);
  self->state = 9;
  return self;
}
