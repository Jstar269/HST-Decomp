/* HSTMATCH module=EBOOT.BIN start=0x001e2da8 end=0x001e30a8 symbol=FUN_001e2da8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loops over the tables and the typed rows; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

extern unsigned char DAT_003417b8;
extern int DAT_002c8ad8[];
extern int DAT_002c8b10[];
extern int DAT_002c8b50[];
extern int DAT_002c8ba8[];
extern int DAT_002c8be0[];
extern int DAT_002c8c18[];
extern void FUN_000ffb3c(void *, int);

/* Row ranges toggled by the flag: rows 0x75-0x76 and rows 0x77-0x7a get opposite values. */
enum { ROW_FIRST_A = 0x75, ROW_LAST_A = 0x76, ROW_FIRST_B = 0x77, ROW_LAST_B = 0x7a };

/* Show or hide the screen's widgets for the given kind, using the id tables below. */
void FUN_001e2da8(ResultScreen *self, int kind)
{
    unsigned char *flag = &DAT_003417b8;
    switch (kind) {
    case 1:
        if (*flag != 1) {
            for (unsigned i = 0; i < 14; i++)
                FUN_000ffb3c(self->row[DAT_002c8ad8[i]].widget, 1);
            for (unsigned i = 0; i < 22; i++)
                FUN_000ffb3c(self->row[DAT_002c8b50[i]].widget, 1);
            for (unsigned i = 0; i < 14; i++)
                FUN_000ffb3c(self->cellB[DAT_002c8ba8[i]].widget, 1);
            for (unsigned i = 0; i < 2; i++)
                FUN_000ffb3c(self->cellA[DAT_002c8c18[i]].widget, 1);
        }
        break;
    case 2:
        if (*flag != 1) {
            for (unsigned i = 0; i < 16; i++)
                FUN_000ffb3c(self->row[DAT_002c8b10[i]].widget, 1);
            for (unsigned i = 0; i < 22; i++)
                FUN_000ffb3c(self->row[DAT_002c8b50[i]].widget, 1);
            for (unsigned i = 0; i < 14; i++)
                FUN_000ffb3c(self->cellB[DAT_002c8be0[i]].widget, 1);
            for (unsigned i = 0; i < 2; i++)
                FUN_000ffb3c(self->cellA[DAT_002c8c18[i]].widget, 1);
        }
        break;
    }
    if (*flag == 1) {
        for (int k = ROW_FIRST_A; k <= ROW_LAST_A; k++)
            FUN_000ffb3c(self->row[k].widget, 1);
        for (int k = ROW_FIRST_B; k <= ROW_LAST_B; k++)
            FUN_000ffb3c(self->row[k].widget, 0);
    } else {
        for (int k = ROW_FIRST_A; k <= ROW_LAST_A; k++)
            FUN_000ffb3c(self->row[k].widget, 0);
        for (int k = ROW_FIRST_B; k <= ROW_LAST_B; k++)
            FUN_000ffb3c(self->row[k].widget, 1);
    }
}
