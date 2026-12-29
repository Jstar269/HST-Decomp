/* HSTMATCH module=hstp_trans_main.prx start=0x00177620 end=0x00177684 symbol=FUN_00177620 lang=c99 */
/* Clone of src/eboot/table_entry_ptr_0016b45c.c (hstclone.py tag fm1): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): return the row of the bounded record table; exact match verified; names and types await human review. */
/* Bounds-checked pointer into a record table: 15 rows of 56 bytes, 4 records of 12 bytes each inside a row,
   records start at +0xd0 of DAT_003eb004. Out-of-range either index returns 0. */
#include "hst/record_table.h"

extern RecordTable DAT_003eb004;

RecordRow *FUN_00177620(int a0, int a1)
{
    if (a0 >= 0) {
        if (a0 < 15) {
            if (a1 >= 0) {
                if (a1 < 4)
                    return &DAT_003eb004.rec[a0].row[a1];
            }
        }
    }
    return 0;
}
