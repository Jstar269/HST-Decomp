/* HSTMATCH module=EBOOT.BIN start=0x0005c900 end=0x0005c954 symbol=FUN_0005c900 lang=c99 */
/* Clone of src/sharing_main/FUN_0005d68c.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the allocation pointer and count; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x18];
  int count;
  void *data;
} Buffer;

extern void FUN_000009e4();
extern void *FUN_00000a90();

void FUN_0005c900(Buffer *self, int count)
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
