/* HSTMATCH module=EBOOT.BIN start=0x00124274 end=0x0012441c symbol=FUN_00124274 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from the Ghidra-transcribed wip/free_slot_search_00124274.c, rewritten as two for loops); exact match verified; names and types await human review. */
/* Scans the 225-entry table at 0x33b584 (stride 0x58, wrapping index 224 back to 0) from the stored cursor for an entry of type 3 (type 2 and cursor DAT_002da1a0 when the host byte at +0x79 is nonzero) whose count is positive and that the 0x1252fc test accepts; stores the cursor and the test result in DAT_002da1a8, and copies a non-negative DAT_002da1a8 to host+0x58. */
#include "hst/scan_slot.h"

extern int DAT_00338b44;
extern int DAT_0033b494;
extern int DAT_002da1a0;
extern int DAT_002da1a8;
extern ScanSlot DAT_0033b584[];

extern "C" {
int FUN_000de208(int, int);
int FUN_001252fc(ScanHost *, int);
}

extern "C" void FUN_00124274(ScanHost *self)
{
    if (FUN_000de208(DAT_00338b44, -1) != 0) {
        self->flag = 0;
    }
    if (self->flag == 0) {
        for (int i = DAT_0033b494 + 1; i <= 0xe0; i++) {
            ScanSlot *s = &DAT_0033b584[i];
            if (i < 0) {
                continue;
            }
            if (i == 0xe0) {
                i = -1;
                continue;
            }
            if (s->type == 3 && s->count > 0) {
                int r = FUN_001252fc(self, i);
                if (r >= 0) {
                    DAT_0033b494 = i;
                    DAT_002da1a8 = r;
                    break;
                }
            }
        }
    } else {
        for (int i = DAT_002da1a0 + 1; i <= 0xe0; i++) {
            ScanSlot *s = &DAT_0033b584[i];
            if (i < 0) {
                continue;
            }
            if (i == 0xe0) {
                i = -1;
                continue;
            }
            if (s->type == 2 && s->count > 0) {
                int r = FUN_001252fc(self, i);
                if (r >= 0) {
                    DAT_002da1a0 = i;
                    DAT_002da1a8 = r;
                    break;
                }
            }
        }
    }
    if (DAT_002da1a8 >= 0) {
        self->result = DAT_002da1a8;
    }
}
