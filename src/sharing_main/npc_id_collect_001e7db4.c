/* HSTMATCH module=hstp_trans_main.prx start=0x001e7db4 end=0x001e7f94 symbol=FUN_001e7db4 lang=c99 */
/* Reconstruction by an AI agent: port of npc_id_collect_001d9cfc.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern int DAT_003f3b1c;
extern int DAT_003eb004;
extern const char DAT_00392bc0[];
extern const char DAT_00392bec[];
extern const char DAT_00392bf4[];
extern void FUN_001df9b4(const char *, ...);
extern int FUN_0029027c(int);
extern int FUN_00290284(int, int);
extern unsigned FUN_001ce4f4(int, int, int);

/* Collect modes (param 2). */
enum {
    COLLECT_ALL = 0,       /* every entry */
    COLLECT_MATCHING = 1,  /* entries whose FUN_001ce4f4 lookup result is 4 or 5 */
    COLLECT_FLAGGED = 2    /* entries with the flag byte set */
};

/* Table entry: a flag byte and a halfword id. */
struct Entry {
    char pad[0x25];
    unsigned char flag;  /* 0x25 */
    short id;            /* 0x26 */
};

/* Writes the ids of the entries selected by mode into out and returns how many were written. */
int FUN_001e7db4(int *out, int mode)
{
    int count;
    int i;
    int size;
    struct Entry *e;

    count = 0;
    if (mode == COLLECT_MATCHING) {
        i = 0;
        size = FUN_0029027c(DAT_003f3b1c);
        if (size >= 1) {
            do {
                e = (struct Entry *)FUN_00290284(DAT_003f3b1c, i);
                if (e != 0) {
                    if (((FUN_001ce4f4(DAT_003eb004, 5, e->id) & 0xff) - 4) < 2) {
                        count++;
                        *out = e->id;
                        out++;
                    }
                }
                i++;
                size = FUN_0029027c(DAT_003f3b1c);
            } while (i < size);
        }
    } else if (mode == COLLECT_ALL) {
        i = 0;
        size = FUN_0029027c(DAT_003f3b1c);
        if (size > 0) {
            do {
                e = (struct Entry *)FUN_00290284(DAT_003f3b1c, i);
                if (e != 0) {
                    count++;
                    *out = e->id;
                    out++;
                }
                i++;
                size = FUN_0029027c(DAT_003f3b1c);
            } while (i < size);
        }
    } else if (mode == COLLECT_FLAGGED) {
        i = 0;
        size = FUN_0029027c(DAT_003f3b1c);
        if (size > 0) {
            do {
                e = (struct Entry *)FUN_00290284(DAT_003f3b1c, i);
                if (e != 0 && e->flag != 0) {
                    count++;
                    *out = e->id;
                    out++;
                }
                i++;
                size = FUN_0029027c(DAT_003f3b1c);
            } while (i < size);
        }
    } else {
        FUN_001df9b4(DAT_00392bc0, DAT_00392bec, DAT_00392bf4, 2404);
        for (;;) {}
    }
    return count;
}
