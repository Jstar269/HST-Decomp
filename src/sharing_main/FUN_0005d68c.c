/* HSTMATCH module=hstp_trans_main.prx start=0x0005d68c end=0x0005d6e0 symbol=FUN_0005d68c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): type the allocation pointer and count; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x18];
  int count;
  void *data;
} Buffer;

extern void FUN_000009e4();
extern void *FUN_00000a90();

void FUN_0005d68c(Buffer *self, int count)
{
  void *data;

  if (self->data != 0) {
    FUN_000009e4(self->data);
    self->data = 0;
  }
  self->count = count;
  if (0 < count) {
    data = FUN_00000a90(count << 5);
    self->data = data;
  }
}
