/* HSTMATCH module=hstp_trans_main.prx start=0x00123adc end=0x00123b54 symbol=FUN_00123adc lang=c99 */
/* Clone of src/eboot/clear_nested_fields_00118908.c (hstclone.py tag c20s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): clear the four banks with nested array loops; exact match verified; names and types await human review. */

/* Zeroes the four-int array at +0xf4 and the table of 4 banks x 2 rows x 11 ints at +0x104. */
#include "hst/actor_state.h"

void FUN_00123adc(StateBanks *self)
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
