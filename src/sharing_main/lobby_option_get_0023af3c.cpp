/* HSTMATCH module=hstp_trans_main.prx start=0x0023af3c end=0x0023b388 symbol=FUN_0023af3c lang=c++ rodata=0x002da09c */
/* Reconstruction by an AI agent: port of lobby_option_get_0022b6a0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_option_record.h"

extern "C" LobbyOptionRecord *DAT_003ea8e8;

/* Read option `kind` (0 to 22) of row `row`; 0 for any other option. */
extern "C" int FUN_0023af3c(int row, int kind)
{
    int value = 0;
    switch (kind) {
    case 0:
        value = DAT_003ea8e8->rows[row].v0;
        break;
    case 1:
        value = DAT_003ea8e8->rows[row].v1;
        break;
    case 2:
        value = DAT_003ea8e8->rows[row].v2;
        break;
    case 3:
        value = DAT_003ea8e8->rows[row].v3;
        break;
    case 4:
        value = DAT_003ea8e8->rows[row].v4;
        break;
    case 5:
        value = DAT_003ea8e8->rows[row].v5;
        break;
    case 6:
        value = DAT_003ea8e8->rows[row].v6;
        break;
    case 7:
        value = DAT_003ea8e8->rows[row].v7;
        break;
    case 8:
        value = DAT_003ea8e8->rows[row].v8;
        break;
    case 9:
        value = DAT_003ea8e8->rows[row].v9;
        break;
    case 10:
        value = DAT_003ea8e8->rows[row].v10;
        break;
    case 11:
        value = DAT_003ea8e8->rows[row].v11;
        break;
    case 12:
        value = DAT_003ea8e8->rows[row].v12;
        break;
    case 13:
        value = DAT_003ea8e8->rows[row].v13;
        break;
    case 14:
        value = DAT_003ea8e8->rows[row].v14;
        break;
    case 15:
        value = DAT_003ea8e8->rows[row].v15;
        break;
    case 16:
        value = DAT_003ea8e8->rows[row].v16;
        break;
    case 17:
        value = DAT_003ea8e8->rows[row].v17;
        break;
    case 18:
        value = DAT_003ea8e8->rows[row].v18;
        break;
    case 19:
        value = DAT_003ea8e8->rows[row].v19;
        break;
    case 20:
        value = DAT_003ea8e8->rows[row].v20;
        break;
    case 21:
        value = DAT_003ea8e8->rows[row].v21;
        break;
    case 22:
        value = DAT_003ea8e8->rows[row].v22;
        break;
    }
    return value;
}
