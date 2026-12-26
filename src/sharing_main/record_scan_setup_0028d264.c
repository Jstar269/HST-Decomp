/* HSTMATCH module=hstp_trans_main.prx start=0x0028d264 end=0x0028d378 symbol=FUN_0028d264 lang=c99 */
/* Reconstruction by an AI agent: port of record_scan_setup_0027bf24.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/table_player.h"

extern TableRec *DAT_003f3b14;
extern const char DAT_003a73f4[];
extern const char DAT_003a7420[];
extern const char DAT_003a7434[];
extern void FUN_0028d238(const char *, ...);
extern void FUN_0028d638(float, TablePlayer *, TableRec *, TableRec *);
extern int FUN_0028dae4(TablePlayer *, int);

/* Scan the table for the first usable record with the given key and make it the override, then start the transition. */
void FUN_0028d264(TablePlayer *self, int key, int kind, int param_4)
{
  int idx = -1;
  int i = 0;

  self->time = 0;
  self->offset = 0;
  while (i < TABLE_REC_COUNT) {
    TableRec *r = &DAT_003f3b14[i];
    if (key == r->key && r->unk3c > 0) {
      idx = FUN_0028dae4(self, i);
      if (idx >= 0) break;
      if (!(idx >= 0)) {
        FUN_0028d238(DAT_003a73f4, DAT_003a7420, DAT_003a7434, 219);
        for (;;) {
        }
      }
    }
    i++;
  }
  self->override_idx = idx;
  self->override_kind = kind;
  FUN_0028d638((float)param_4, self,
               &DAT_003f3b14[self->cur],
               &DAT_003f3b14[idx]);
}
