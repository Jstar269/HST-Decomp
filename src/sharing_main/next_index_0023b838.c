/* HSTMATCH module=hstp_trans_main.prx start=0x0023b838 end=0x0023b950 symbol=FUN_0023b838 lang=c99 */
/* Reconstruction by an AI agent: port of next_index_0022be84.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0039af44[];
extern const char DAT_0039b140[];
extern const char DAT_0039afa8[];
extern void FUN_00239f10(const char *, ...);
extern const char DAT_0039aff4[];
extern int FUN_0023af3c(int, int);
extern void FUN_0023a8c8(int, int, int);

/* Read entry `slot` of the object, wrap it into [0, count), store its successor (skipping 0 when skip_zero is set and count > 1) and return the wrapped value. */
int FUN_0023b838(int obj, int slot, int count, int skip_zero)
{
    int cur;
    int next;

    if (!(obj >= 0 && obj <= 1024)) { FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 400); for (;;) {} }
    if (!(slot >= 0 && slot <= 24)) { FUN_00239f10(DAT_0039af44, DAT_0039b140, DAT_0039afa8, 401); for (;;) {} }
    cur = FUN_0023af3c(obj, slot);
    if (cur >= count) {
        cur = 0;
    }
    next = (cur + 1) % count;
    if (skip_zero != 0 && next == 0 && 1 < count) {
        next = next + 1;
    }
    FUN_0023a8c8(obj, slot, next);
    return cur;
}
