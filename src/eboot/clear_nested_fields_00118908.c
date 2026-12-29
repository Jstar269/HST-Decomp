/* HSTMATCH module=EBOOT.BIN start=0x00118908 end=0x00118980 symbol=FUN_00118908 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Codex, gpt-6.3-astra): clear the four banks with nested array loops; exact match verified; names and types await human review. */

/* Zeroes the four-int array at +0xf4 and the table of 4 banks x 2 rows x 11 ints at +0x104. */
#include "hst/actor_state.h"

void FUN_00118908(StateBanks *self)
{
  int outer, middle, inner;
  for (outer = 0; outer < 4; ++outer) {
    self->values[outer] = 0;
    for (middle = 0; middle < 2; ++middle) {
      for (inner = 0; inner < 11; ++inner) {
        self->banks[outer][middle][inner] = 0;
      }
    }
  }
}
