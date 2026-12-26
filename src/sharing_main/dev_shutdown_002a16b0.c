/* HSTMATCH module=hstp_trans_main.prx start=0x002a16b0 end=0x002a19e0 symbol=FUN_002a16b0 lang=c99 helpers=FUN_002a130c@0x002a130c-0x002a1338 */
/* Reconstruction by an AI agent: port of dev_shutdown_0028ff38.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Dev {
    char pad0[0x28];
    unsigned char active;
    unsigned char f29;
    unsigned char busy;
    char pad2b;
    void *buf2c;
    char pad30[0x48 - 0x30];
    int h48;
    char pad4c[0x64 - 0x4c];
    int h64;
    char pad68[0x80 - 0x68];
    int h80;
    char pad84[4];
    int h88;
    char pad8c[0xd4 - 0x8c];
    void *bufs[2];
    char paddc[4];
    int fe0;
    void *bufe4;
    char pade8[0x1ec - 0xe8];
    unsigned char f1ec;
};

extern unsigned char DAT_003f3b3c;
extern char DAT_002db1f0[];
extern char DAT_002db218[];
extern char DAT_003a81d0[];
extern char DAT_003a81fc[];
extern char DAT_003a8224[];
extern char DAT_003a8254[];
extern char DAT_003a8274[];
extern char DAT_003a82a0[];
extern char DAT_003a8360[];

static void FUN_002a130c(...) {}
extern void FUN_000104e0(void *);
extern int FUN_000624e0(void);
extern void FUN_002a1b24(void);
extern void FUN_002a2024(struct Dev *);
extern int FUN_002c7670(int);
extern int FUN_002c76a8(int);
extern void FUN_002c76f8(int);
extern int FUN_002c7720(int, int);
extern int FUN_002c7748(int);
extern int FUN_002c77a8(int);
extern int FUN_002c7a60(int);
extern int FUN_002c7ad8(void);
extern int FUN_002c7c40(struct Dev *);
extern int FUN_002c7c60(struct Dev *);

int FUN_002a16b0(struct Dev *d)
{
    int e;
    unsigned i;
    if (d->active == 0)
        return 1;
    FUN_002a130c(DAT_003a8360);
    for (;;) {
        if (DAT_003f3b3c != 0)
            break;
        e = FUN_002c7c60(d);
        if (e < 0 || e == 1)
            break;
        FUN_002c76f8(1000);
    }
    d->busy = 1;
    for (;;) {
        if (FUN_002c76a8(d->h48) >= 0)
            break;
        FUN_002c76f8(100000);
    }
    if (d->h48 >= 0) {
        e = FUN_002c7720(d->h48, 0);
        if (e != 0)
            FUN_002a130c(DAT_002db218, e);
    }
    if (d->h80 >= 0) {
        e = FUN_002c7720(d->h80, 0);
        if (e != 0)
            FUN_002a130c(DAT_002db218, e);
    }
    if (d->h64 >= 0) {
        e = FUN_002c7720(d->h64, 0);
        if (e != 0)
            FUN_002a130c(DAT_002db218, e);
    }
    if (d->h48 >= 0) {
        e = FUN_002c7748(d->h48);
        if (e != 0)
            FUN_002a130c(DAT_002db1f0, e);
        d->h48 = -1;
    }
    if (d->h80 >= 0) {
        e = FUN_002c7748(d->h80);
        if (e != 0)
            FUN_002a130c(DAT_002db1f0, e);
        d->h80 = -1;
    }
    if (d->h64 >= 0) {
        e = FUN_002c7748(d->h64);
        if (e != 0)
            FUN_002a130c(DAT_002db1f0, e);
        d->h64 = -1;
    }
    for (i = 0; i < 2; i++) {
        if (d->bufs[i] != 0) {
            FUN_000104e0(d->bufs[i]);
            d->bufs[i] = 0;
        }
    }
    if (d->bufe4 != 0) {
        FUN_000104e0(d->bufe4);
        d->bufe4 = 0;
    }
    e = FUN_002c7670(d->h88);
    if (e != 0)
        FUN_002a130c(DAT_003a81d0, e);
    FUN_002a2024(d);
    e = FUN_002c7c40(d);
    if (e != 0)
        FUN_002a130c(DAT_003a81fc, e);
    e = FUN_002c77a8(0);
    if (e < 0)
        FUN_002a130c(DAT_003a8224, e);
    e = FUN_002c7ad8();
    if (e != 0)
        FUN_002a130c(DAT_003a8254, e);
    e = FUN_002c7a60(0x303);
    if (e < 0)
        FUN_002a130c(DAT_003a8274, e);
    e = FUN_000624e0();
    if (e != 0)
        FUN_002a130c(DAT_003a82a0, e);
    if (d->f1ec != 0)
        FUN_002a1b24();
    if (d->buf2c != 0) {
        FUN_000104e0(d->buf2c);
        d->buf2c = 0;
    }
    d->fe0 = 0;
    d->f29 = 0;
    d->active = 0;
    d->busy = 0;
    return 0;
}
