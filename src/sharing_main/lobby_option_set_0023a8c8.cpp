/* HSTMATCH module=hstp_trans_main.prx start=0x0023a8c8 end=0x0023af3c symbol=FUN_0023a8c8 lang=c++ rodata=0x002da040 */
/* Reconstruction by an AI agent: port of lobby_option_set_0022b02c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_option_record.h"

extern "C" LobbyOptionRecord *DAT_003ea8e8;

/* Store `value` as option `kind` (0 to 22) of row `row`. */
extern "C" void FUN_0023a8c8(int row, int kind, int value)
{
    switch (kind) {
    case 0:
        DAT_003ea8e8->rows[row].v0 = value;
        break;
    case 1:
        DAT_003ea8e8->rows[row].v1 = value;
        break;
    case 2:
        DAT_003ea8e8->rows[row].v2 = value;
        break;
    case 3:
        DAT_003ea8e8->rows[row].v3 = value;
        break;
    case 4:
        DAT_003ea8e8->rows[row].v4 = value;
        break;
    case 5:
        DAT_003ea8e8->rows[row].v5 = value;
        break;
    case 6:
        DAT_003ea8e8->rows[row].v6 = value;
        break;
    case 7:
        DAT_003ea8e8->rows[row].v7 = value;
        break;
    case 8:
        DAT_003ea8e8->rows[row].v8 = value;
        break;
    case 9:
        DAT_003ea8e8->rows[row].v9 = value;
        break;
    case 10:
        DAT_003ea8e8->rows[row].v10 = value;
        break;
    case 11:
        DAT_003ea8e8->rows[row].v11 = value;
        break;
    case 12:
        DAT_003ea8e8->rows[row].v12 = value;
        break;
    case 13:
        DAT_003ea8e8->rows[row].v13 = value;
        break;
    case 14:
        DAT_003ea8e8->rows[row].v14 = value;
        break;
    case 15:
        DAT_003ea8e8->rows[row].v15 = value;
        break;
    case 16:
        DAT_003ea8e8->rows[row].v16 = value;
        break;
    case 17:
        DAT_003ea8e8->rows[row].v17 = value;
        break;
    case 18:
        DAT_003ea8e8->rows[row].v18 = value;
        break;
    case 19:
        DAT_003ea8e8->rows[row].v19 = value;
        break;
    case 20:
        DAT_003ea8e8->rows[row].v20 = value;
        break;
    case 21:
        DAT_003ea8e8->rows[row].v21 = value;
        break;
    case 22:
        DAT_003ea8e8->rows[row].v22 = value;
        break;
    }
}
