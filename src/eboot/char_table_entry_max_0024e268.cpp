/* HSTMATCH module=EBOOT.BIN start=0x0024e268 end=0x0024e2d0 symbol=FUN_0024e268 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" int DAT_002fbefc;

/* const-reference Max returning the reference (retail selects between the global and a stack slot) */
static inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }

#define GROUP_ENTRIES 16  /* entries per group */

struct TableEntry {
    char pad00[4];
    signed char value;    /* 0x04 */
    char pad05;
};

struct TableGroup {
    TableEntry entry[GROUP_ENTRIES];
};

/* The value of an entry in the group chosen by the flag, minus 1, floored at DAT_002fbefc. */
extern "C" int FUN_0024e268(TableGroup *table, int use_first_group, int index)
{
    unsigned char sel = (use_first_group != 0) ^ 1;
    int v = table[sel].entry[index].value - 1;
    return Max(v, DAT_002fbefc);
}
