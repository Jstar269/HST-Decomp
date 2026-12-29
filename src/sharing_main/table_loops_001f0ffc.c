/* HSTMATCH module=hstp_trans_main.prx start=0x001f0ffc end=0x001f12fc symbol=FUN_001f0ffc lang=c99 */
/* Clone of src/eboot/table_loops_001e2da8.c (hstclone.py tag c21sn1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loops over the tables and the typed rows; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

extern unsigned char DAT_003eaaf0;
extern int DAT_002d8f18[];
extern int DAT_002d8f50[];
extern int DAT_002d8f90[];
extern int DAT_002d8fe8[];
extern int DAT_002d9020[];
extern int DAT_002d9058[];
extern void FUN_00105470(void *, int);

/* Row ranges toggled by the flag: rows 0x75-0x76 and rows 0x77-0x7a get opposite values. */
enum { ROW_FIRST_A = 0x75, ROW_LAST_A = 0x76, ROW_FIRST_B = 0x77, ROW_LAST_B = 0x7a };

/* Show or hide the screen's widgets for the given kind, using the id tables below. */
void FUN_001f0ffc(ResultScreen *self, int kind)
{
    unsigned char *flag = &DAT_003eaaf0;
    switch (kind) {
    case 1:
        if (*flag != 1) {
            for (unsigned i = 0; i < 14; i++)
                FUN_00105470(self->row[DAT_002d8f18[i]].widget, 1);
            for (unsigned i = 0; i < 22; i++)
                FUN_00105470(self->row[DAT_002d8f90[i]].widget, 1);
            for (unsigned i = 0; i < 14; i++)
                FUN_00105470(self->cellB[DAT_002d8fe8[i]].widget, 1);
            for (unsigned i = 0; i < 2; i++)
                FUN_00105470(self->cellA[DAT_002d9058[i]].widget, 1);
        }
        break;
    case 2:
        if (*flag != 1) {
            for (unsigned i = 0; i < 16; i++)
                FUN_00105470(self->row[DAT_002d8f50[i]].widget, 1);
            for (unsigned i = 0; i < 22; i++)
                FUN_00105470(self->row[DAT_002d8f90[i]].widget, 1);
            for (unsigned i = 0; i < 14; i++)
                FUN_00105470(self->cellB[DAT_002d9020[i]].widget, 1);
            for (unsigned i = 0; i < 2; i++)
                FUN_00105470(self->cellA[DAT_002d9058[i]].widget, 1);
        }
        break;
    }
    if (*flag == 1) {
        for (int k = ROW_FIRST_A; k <= ROW_LAST_A; k++)
            FUN_00105470(self->row[k].widget, 1);
        for (int k = ROW_FIRST_B; k <= ROW_LAST_B; k++)
            FUN_00105470(self->row[k].widget, 0);
    } else {
        for (int k = ROW_FIRST_A; k <= ROW_LAST_A; k++)
            FUN_00105470(self->row[k].widget, 0);
        for (int k = ROW_FIRST_B; k <= ROW_LAST_B; k++)
            FUN_00105470(self->row[k].widget, 1);
    }
}
