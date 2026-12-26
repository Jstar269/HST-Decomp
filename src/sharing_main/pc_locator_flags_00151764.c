/* HSTMATCH module=hstp_trans_main.prx start=0x00151764 end=0x00151a24 symbol=FUN_00151764 lang=c99 */
/* Reconstruction by an AI agent: port of pc_locator_flags_00145f94.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char *FUN_00014d64(char *, char *);
extern int FUN_0000fe64(char);
extern void FUN_000149a8(char *, char *);
extern int FUN_0000d644(char *);
extern void FUN_0014db60(const char *, ...);
extern const char DAT_00382db8[];
extern const char DAT_00382df0[];
extern const char DAT_0038340c[];
extern const char DAT_00383424[];
extern const char DAT_00383434[];
extern const char DAT_00383444[];
extern const char DAT_00383450[];
extern char DAT_00382e8c[];
extern char DAT_00382e98[];
extern char DAT_00383048[];
extern char DAT_0038304c[];
extern char DAT_00383464[];
extern char *DAT_0038338c[];
extern char *DAT_003833dc[];
extern char *DAT_003833e0[];

#define TAG_COUNT 4   /* marker names tested for the flag bits */
#define ALIAS_COUNT 6 /* name/replacement pairs searched */

/* Scan a locator path for marker names and return them as a bit mask; also reports a matched alias (index and replacement name) and a numeric suffix. */
unsigned FUN_00151764(int unused, unsigned *out_index, char *path, char *out_name,
                      unsigned *out_suffix)
{
    unsigned n;
    unsigned bits;
    char **tab;
    char *p;
    char *h;
    char *hit;

    bits = 0;
    n = 0;
    tab = DAT_0038338c;
    do {
        if (FUN_00014d64(path, *tab) != 0)
            bits |= 1 << n;
        n++;
        tab++;
    } while (n < TAG_COUNT);
    if (FUN_00014d64(path, DAT_00382e8c) != 0)
        return bits;
    if (FUN_00014d64(path, DAT_00382e98) != 0)
        return bits;
    h = FUN_00014d64(path, DAT_00383048);
    if (h != 0 && FUN_0000fe64(h[3]) != 0)
        return bits;
    if (FUN_00014d64(path, DAT_0038304c) != 0)
        return bits;
    if (!(path[0] == 'c' || path[0] == 'L')) {
        FUN_0014db60(DAT_00382db8, DAT_0038340c, DAT_00382df0, 1664);
        for (;;) {}
    }
    if (!FUN_0000fe64(path[1])) {
        FUN_0014db60(DAT_00382db8, DAT_00383424, DAT_00382df0, 1665);
        for (;;) {}
    }
    if (!FUN_0000fe64(path[2])) {
        FUN_0014db60(DAT_00382db8, DAT_00383434, DAT_00382df0, 1666);
        for (;;) {}
    }
    if (!(path[3] == '_')) {
        FUN_0014db60(DAT_00382db8, DAT_00383444, DAT_00382df0, 1667);
        for (;;) {}
    }
    *out_name = 0;
    n = 0;
    tab = DAT_003833dc;
    do {
        hit = FUN_00014d64(path + 4, *tab);
        if (hit == path + 4) {
            FUN_000149a8(out_name, DAT_003833e0[n * 2]);
            *out_index = n;
            break;
        }
        n++;
        tab += 2;
    } while (n < ALIAS_COUNT);
    if (!(out_name[0] != 0)) {
        FUN_0014db60(DAT_00382db8, DAT_00383450, DAT_00382df0, 1691);
        for (;;) {}
    }
    p = FUN_00014d64(path, DAT_00383464);
    if (p != 0) {
        *out_suffix = FUN_0000d644(p + 2);
        *p = 0;
    } else {
        *out_suffix = 0;
    }
    return bits;
}
