/* HSTMATCH module=hstp_trans_main.prx start=0x00209720 end=0x00209a8c symbol=FUN_00209720 lang=c99 helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Clone of src/eboot/FUN_001fb008_001fb008.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/slot_panel.h"

/* The panel as this function sees it: the entry tables at its end. */
typedef struct PanelTables {
    char pad0000[PANEL_ROWS_OFFSET];
    PanelEntry rows[PANEL_ROWS][PANEL_ROW_ENTRIES]; /* 0x136c */
    PanelEntry list[PANEL_ROW_ENTRIES];             /* 0x776c */
} PanelTables;

extern int *DAT_003e1e48; /* table of entry lists, indexed by kind */
extern char DAT_00396db4[];
extern char DAT_00396dc8[];
extern char DAT_00396ddc[];
extern char DAT_00396dec[];

extern void FUN_0023bc78(void);
extern int FUN_000dca08(void *table, int mode);
extern void *FUN_000dca74(void *table, int mode, int index);

enum { SCRATCH_SIZE = 40 };
extern void *FUN_000114c0(void *dst, int value, int size);
extern void FUN_00209394(void *panel, void *names, void *values,
                         int *count_a, int *count_b, int mode,
                         void *entry, int index);

static void FUN_001fbc18(...) { } /* empty debug-print stub */

/* Rebuilds the panel's entry tables: clears every row entry and the extra list, lets FUN_00209394 fill
   them from the four entry kinds (1, 2, 3 and 5, handed on as mode 1..4), then logs the non-empty entries. */
void FUN_00209720(PanelTables *panel)
{
    char names[SCRATCH_SIZE] = {0};
    char values[SCRATCH_SIZE] = {0};
    int count_a = 0;
    int count_b = 0;
    FUN_0023bc78();

    {
        int row_index;
        int item_index;
        for (row_index = 0; row_index < PANEL_ROWS; row_index++) {
            for (item_index = 0; item_index < PANEL_ROW_ENTRIES; item_index++) {
                FUN_000114c0(&panel->rows[row_index][item_index], 0, PANEL_ENTRY_SIZE);
            }
        }
    }

    {
        int item_index;
        for (item_index = 0; item_index < PANEL_ROW_ENTRIES; item_index++) {
            FUN_000114c0(&panel->list[item_index], 0, PANEL_ENTRY_SIZE);
        }
    }

    {
        int count = FUN_000dca08(DAT_003e1e48, 1);
        int item_index;
        for (item_index = 0; item_index < count; item_index++) {
            void *entry = FUN_000dca74(DAT_003e1e48, 1, item_index);
            if (entry != 0)
                FUN_00209394(panel, names, values, &count_a, &count_b, 1, entry, item_index);
        }
    }

    {
        int count = FUN_000dca08(DAT_003e1e48, 2);
        int item_index;
        for (item_index = 0; item_index < count; item_index++) {
            void *entry = FUN_000dca74(DAT_003e1e48, 2, item_index);
            if (entry != 0)
                FUN_00209394(panel, names, values, &count_a, &count_b, 2, entry, item_index);
        }
    }

    {
        int count = FUN_000dca08(DAT_003e1e48, 3);
        int item_index;
        for (item_index = 0; item_index < count; item_index++) {
            void *entry = FUN_000dca74(DAT_003e1e48, 3, item_index);
            if (entry != 0)
                FUN_00209394(panel, names, values, &count_a, &count_b, 3, entry, item_index);
        }
    }

    {
        int count = FUN_000dca08(DAT_003e1e48, 5);
        int item_index;
        for (item_index = 0; item_index < count; item_index++) {
            void *entry = FUN_000dca74(DAT_003e1e48, 5, item_index);
            if (entry != 0)
                FUN_00209394(panel, names, values, &count_a, &count_b, 4, entry, item_index);
        }
    }

    {
        int row_index;
        int item_index;
        for (row_index = 0; row_index < PANEL_ROWS; row_index++) {
            for (item_index = 0; item_index < PANEL_ROW_ENTRIES; item_index++) {
                PanelEntry *record = &panel->rows[row_index][item_index];
                if (record->active == 0)
                    continue;
                FUN_001fbc18(DAT_00396db4, row_index, item_index, record);
                FUN_001fbc18(DAT_00396dc8, record->unk04, record->unk08);
                FUN_001fbc18(DAT_00396ddc, record->unk0c, record->unk10);
            }
        }
    }

    {
        int item_index;
        for (item_index = 0; item_index < PANEL_ROW_ENTRIES; item_index++) {
            PanelEntry *record = &panel->list[item_index];
            if (record->active != 0) {
                FUN_001fbc18(DAT_00396dec, item_index);
                FUN_001fbc18(DAT_00396dc8, record->unk04, record->unk08);
                FUN_001fbc18(DAT_00396ddc, record->unk0c, record->unk10);
            }
        }
    }
}
