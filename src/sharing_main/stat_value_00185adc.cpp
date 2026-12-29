/* HSTMATCH module=hstp_trans_main.prx start=0x00185adc end=0x00185b70 symbol=FUN_00185adc lang=c++ rodata=0x002d24a0 */
/* Clone of src/eboot/stat_value_001793e8.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review.
   Compiled with strength reduction off, like its neighbours: the loop recomputes i*0xc in each pass. */
#include "hst/list_host.h"

#pragma opt_strength_reduction off

/* Number of records for the given kind (kind 0: sum of the weights in the row table); 0 for unknown kinds. */
extern "C" int FUN_00185adc(ListHost *host, int kind)
{
  int total;
  switch (kind) {
  case 0: {
    unsigned int count = host->rowCount;
    total = 0;
    int i = 0;
    if (count != 0) {
      const StatRow *rows = host->rows;
      do {
        total += rows[i].weight;
        i++;
      } while (i < count);
    }
    break;
  }
  case 1: total = host->list1a.size; break;
  case 2: total = host->list2a.size; break;
  case 3:
  case 4: total = host->list3.size; break;
  case 5: total = host->unk1a8; break;
  default: total = 0; break;
  }
  return total;
}
