/* HSTMATCH module=EBOOT.BIN start=0x0024dd40 end=0x0024dd8c symbol=FUN_0024dd40 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): scanned the nine Aityaku thresholds from highest to lowest; exact match verified; names and types await human review. */
#include "hst/aityaku_table.h"

int FUN_0024dd40(const AityakuTable *table, float value)
{
    int i = AITYAKU_LEVELS - 1;
    do {
        if (table->threshold[i] <= value)
            return i + 1;
        i--;
    } while (i >= 0);
    return 0;
}
