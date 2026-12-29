/* HSTMATCH module=hstp_trans_main.prx start=0x0025df78 end=0x0025dfc4 symbol=FUN_0025df78 lang=c99 */
/* Clone of src/eboot/threshold_search_0024dd40.c (hstclone.py tag c23fbop) corrected by an AI agent (Codex, gpt-6.3-astra): scanned the nine Aityaku thresholds from highest to lowest; exact match verified; names and types await human review. */
#include "hst/aityaku_table.h"

int FUN_0025df78(const AityakuTable *table, float value)
{
    int i = AITYAKU_LEVELS - 1;
    do {
        if (table->threshold[i] <= value)
            return i + 1;
        i--;
    } while (i >= 0);
    return 0;
}
