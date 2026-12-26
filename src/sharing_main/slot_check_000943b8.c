/* HSTMATCH module=hstp_trans_main.prx start=0x000943b8 end=0x00094494 symbol=FUN_000943b8 lang=c99 */
/* Reconstruction by an AI agent: port of slot_check_00092720.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002ceb10[];
extern const char DAT_002ceaec[];
extern const char DAT_002ceae0[];
extern void FUN_00094494(const char *, ...);
/* Slot i occupied: ask FUN_00097064; empty: true for slots 3/4 when flag is 0, or for any negative flag. One shared trailing `return 0;` (nested ifs, no early return 0) gives retail's single `move v0,zero` block that the call arm reaches through a likely slot. */
typedef struct Self Self;
struct Self {
    char pad[0x50];
    int slot[8];
};
extern int FUN_00097064(int);

int FUN_000943b8(Self *self, int i, int flag)
{
    if (!(i >= 0 && i < 6)) { FUN_00094494(DAT_002ceb10, DAT_002ceaec, DAT_002ceae0, 133); for (;;) {} }
    int v = self->slot[i];
    if (v != 0) {
        if (!(i >= 0 && i < 6)) { FUN_00094494(DAT_002ceb10, DAT_002ceaec, DAT_002ceae0, 133); for (;;) {} }
        if (FUN_00097064(v) != 0) {
            return 1;
        }
    } else {
        if ((i == 3 || i == 4) && flag == 0) {
            return 1;
        }
        if (flag < 0) {
            return 1;
        }
    }
    return 0;
}
