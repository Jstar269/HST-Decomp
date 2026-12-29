/* HSTMATCH module=hstp_trans_main.prx start=0x001c68e8 end=0x001c6940 symbol=FUN_001c68e8 lang=c99 */
/* Clone of src/eboot/FUN_001b8bfc.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the list object and its embedded list come from the shared header, without casts through int; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/state_obj.h"

extern void FUN_001c71e4(void *out, void *list, int *first, char **last);
extern void FUN_001c73f4(StateList *list);

/* Constructs the list object: clears the list and the flag and sets the first state, 9. */
ListObj *FUN_001c68e8(ListObj *self)
{
  int out;
  int first;
  char *last;

  FUN_001c73f4(&self->list);
  self->unk0c = 0;
  last = self->list.head;
  first = self->list.tail;
  FUN_001c71e4(&out, &self->list, &first, &last);
  self->state = 9;
  return self;
}
