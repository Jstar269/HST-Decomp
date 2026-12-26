/* HSTMATCH module=hstp_trans_main.prx start=0x0004cfac end=0x0004d2c4 symbol=FUN_0004cfac lang=c++ */
/* Reconstruction by an AI agent: port of file_open_0004ccb8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Net {
    char pad[0x28];
    int state;
};

extern "C" {
extern Net *DAT_003e1e04;
extern unsigned char DAT_003b8ec5;
extern unsigned char DAT_003b8ec7;
extern unsigned char DAT_003b8ec8;
extern char DAT_003b3e6c[];
extern char DAT_003b7ebc[];
extern int DAT_003ba498;
extern unsigned int DAT_003eaae0;
extern char *DAT_0037627c[];
extern char DAT_003762ac[];
extern char DAT_003762b8[];
extern char DAT_00376200[];
extern char DAT_003762c4[];
extern char DAT_003762cc[];
extern char DAT_0037622c[];
extern char DAT_003762d4[];
extern char DAT_003762e0[];
extern char DAT_003762e8[];
extern char DAT_003762fc[];
extern char DAT_00376328[];
int FUN_00049084(void);
void FUN_000be5d8(Net *);
char *FUN_000149a8(char *, const char *);
char *FUN_00014d64(const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_0001c090(void *, const char *);
void FUN_0001c814(void *, const char *);
void FUN_0004cd60(const char *, ...);
int FUN_002c7568(const char *, int, int);
}

extern "C" int FUN_0004cfac(const char *path, int mode, int fix)
{
    if (DAT_003e1e04 != 0 && DAT_003e1e04->state == 11 && FUN_00049084() == 0)
        FUN_000be5d8(DAT_003e1e04);
    if (*path == 0)
        return -1;
    char buf[256];
    char name[256];
    char full[256];
    char alt[256];
    char tmp[256];
    FUN_000149a8(buf, path);
    if (FUN_00014d64(buf, DAT_003762ac) == 0 && FUN_00014d64(buf, DAT_003762b8) == 0) {
        char *p = FUN_00014d64(buf, DAT_00376200);
        if (p != 0)
            FUN_000149a8(p, DAT_003762ac);
    }
    if (fix) {
        char *p = FUN_00014d64(buf, DAT_003762c4);
        if (p != 0)
            FUN_000149a8(p, DAT_003762cc);
    }
    FUN_000149a8(name, buf);
    if (mode == 1) {
        for (char *c = name; *c; c++) {
            if (*c == '/')
                *c = 92;
        }
        if (DAT_003b8ec5 != 0 && FUN_0001c090(DAT_003b3e6c, name)) {
            FUN_0001c814(DAT_003b7ebc, name);
            return 0;
        }
        return -2;
    }
    char *used = full;
    int hasAlt = 0;
    if (DAT_003b8ec8 != 0 && DAT_003b8ec7 == 0) {
        char *p = FUN_00014d64(buf, DAT_0037622c);
        if (p != 0) {
            FUN_000143b0(alt, DAT_003762d4, buf);
            FUN_000143b0(tmp, DAT_003762e0, DAT_0037627c[DAT_003eaae0], p + 4);
            FUN_000149a8(buf, tmp);
            hasAlt = 1;
        } else {
            FUN_0004cd60(DAT_003762e8);
        }
    }
    FUN_000143b0(full, DAT_003762d4, buf);
    int fd = FUN_002c7568(full, mode, mode == 1 ? 0 : 511);
    if (fd < 0 && hasAlt) {
        fd = FUN_002c7568(alt, mode, mode == 1 ? 0 : 511);
        used = alt;
    }
    if (fd >= 0) {
        DAT_003ba498++;
        if (mode == 1) {
            FUN_0004cd60(DAT_003762fc);
            FUN_0004cd60(DAT_00376328, used);
            FUN_0004cd60(DAT_003762fc);
            FUN_0001c814(DAT_003b7ebc, name);
        }
    }
    return fd;
}
