/* HSTMATCH module=hstp_trans_main.prx start=0x0025e4a0 end=0x0025e508 symbol=FUN_0025e4a0 lang=c++ */
/* Clone of src/eboot/char_table_entry_max_0024e268.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" int DAT_003a4910;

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

/* The value of an entry in the group chosen by the flag, minus 1, floored at DAT_003a4910. */
extern "C" int FUN_0025e4a0(TableGroup *table, int use_first_group, int index)
{
    unsigned char sel = (use_first_group != 0) ^ 1;
    int v = table[sel].entry[index].value - 1;
    return Max(v, DAT_003a4910);
}
