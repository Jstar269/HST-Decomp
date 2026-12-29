/* HSTMATCH module=EBOOT.BIN start=0x0016b45c end=0x0016b4c0 symbol=FUN_0016b45c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): return the row of the bounded record table; exact match verified; names and types await human review. */
/* Bounds-checked pointer into a record table: 15 rows of 56 bytes, 4 records of 12 bytes each inside a row,
   records start at +0xd0 of DAT_00341ccc. Out-of-range either index returns 0. */
#include "hst/record_table.h"

extern RecordTable DAT_00341ccc;

RecordRow *FUN_0016b45c(int a0, int a1)
{
    if (a0 >= 0) {
        if (a0 < 15) {
            if (a1 >= 0) {
                if (a1 < 4)
                    return &DAT_00341ccc.rec[a0].row[a1];
            }
        }
    }
    return 0;
}
