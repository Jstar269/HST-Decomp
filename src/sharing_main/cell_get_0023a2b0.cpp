/* HSTMATCH module=hstp_trans_main.prx start=0x0023a2b0 end=0x0023a3c0 symbol=FUN_0023a2b0 lang=c++ */
/* Reconstruction by an AI agent: port of cell_get_0022ab44.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0039af44[];
extern const char DAT_0039b058[];
extern const char DAT_0039afa8[];
extern "C" void FUN_00239f10(const char *, ...);
extern const char DAT_0039aff4[];
#include "hst/side_table.h"

/* Table rows as flat bytes (the four five-byte arrays of SideRow). */
struct FlatRow { unsigned char cell[sizeof(SideRow)]; };
struct FlatTable { char pad[SIDE_TABLE_ROW_OFFSET]; FlatRow rows[1]; };
extern FlatTable *DAT_003ea8e8;
extern "C" int FUN_0023a058(int, int);

/* Returns the a entry of a table row at column col, from the second side when the status helper returns 1 (the
   status is also stored through status_out when it is not null). */
extern "C" unsigned char FUN_0023a2b0(int row, int col, int *status_out)
{
    if (!(row >= 0 && row <= 1024)) { FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 154); for (;;) {} }
    if (!(col >= 0 && col < 5)) { FUN_00239f10(DAT_0039af44, DAT_0039b058, DAT_0039afa8, 155); for (;;) {} }
    int status = FUN_0023a058(row, col);
    if (status_out != 0) {
        *status_out = status;
    }
    if (status == SIDE_SECOND) {
        int col2 = col + SIDE1_A_OFFSET;
        return DAT_003ea8e8->rows[row].cell[col2];
    }
    return DAT_003ea8e8->rows[row].cell[col];
}
