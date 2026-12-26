/* HSTMATCH module=hstp_trans_main.prx start=0x002a1338 end=0x002a16b0 symbol=FUN_002a1338 lang=c++ helpers=FUN_002a130c@0x002a130c-0x002a1338 */
/* Reconstruction by an AI agent: port of psmf_finalize_for_suspend_0028fb70.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Sock {
    unsigned int vtable;
    char pad04[16];
    int handle;
    char pad18[4];
};

struct Player {
    char pad00[0x28];
    unsigned char ready;
    unsigned char started;
    unsigned char closing;
    char pad2b;
    void *work_buf;
    int unk30;
    Sock a;
    Sock b;
    Sock c;
    int pipe;
    char pad8c[0xd4 - 0x8c];
    void *bufs[2];
    char paddc[4];
    int unke0;
    void *unke4;
    char pade8[0x1ec - 0xe8];
    unsigned char wave;
};

extern "C" {
extern char DAT_003a82e4[];
extern char DAT_003a8310[];
extern char DAT_002db218[];
extern char DAT_002db1f0[];
extern char DAT_003a8334[];
extern char DAT_003a81fc[];
extern char DAT_003a8224[];
extern char DAT_003a81d0[];
extern char DAT_003a8254[];
extern char DAT_003a8274[];
extern char DAT_003a82a0[];
static void FUN_002a130c(...) { }
int FUN_002c7c60(Player *);
int FUN_002c7c00(Player *);
int FUN_002c7720(int, int);
int FUN_002c7748(int);
int FUN_002c76a8(int);
void FUN_002c76f8(int);
int FUN_002c7c58(Player *);
int FUN_002c7c40(Player *);
int FUN_002c77a8(int);
int FUN_002c7670(int);
int FUN_002c7ad8(void);
int FUN_002c7a60(int);
int FUN_000624e0(void);
void FUN_002a1b24(void);
void FUN_000104e0(void *);
}

static inline void WaitEnd(Sock *s)
{
    if (s->handle >= 0) {
        int r = FUN_002c7720(s->handle, 0);
        if (r != 0)
            FUN_002a130c(DAT_002db218, r);
    }
}

static inline void Delete(Sock *s)
{
    if (s->handle >= 0) {
        int r = FUN_002c7748(s->handle);
        if (r != 0)
            FUN_002a130c(DAT_002db1f0, r);
        s->handle = -1;
    }
}

extern "C" int FUN_002a1338(Player *self)
{
    if (self->ready == 0)
        return 1;
    FUN_002a130c(DAT_003a82e4);
    self->closing = 1;
    int st = FUN_002c7c60(self);
    bool active = st != (int)0x80616001 && st != 0 && st != 1;
    int r;
    if (active) {
        r = FUN_002c7c00(self);
        if (r != 0)
            FUN_002a130c(DAT_003a8310, r);
    }
    WaitEnd(&self->c);
    Delete(&self->c);
    WaitEnd(&self->b);
    Delete(&self->b);
    for (;;) {
        if (FUN_002c76a8(self->a.handle) >= 0)
            break;
        FUN_002c76f8(100000);
    }
    WaitEnd(&self->a);
    Delete(&self->a);
    if (active) {
        r = FUN_002c7c58(self);
        if (r != 0)
            FUN_002a130c(DAT_003a8334, r);
    }
    r = FUN_002c7c40(self);
    if (r != 0)
        FUN_002a130c(DAT_003a81fc, r);
    r = FUN_002c77a8(0);
    if (r < 0)
        FUN_002a130c(DAT_003a8224, r);
    r = FUN_002c7670(self->pipe);
    if (r != 0)
        FUN_002a130c(DAT_003a81d0, r);
    r = FUN_002c7ad8();
    if (r != 0)
        FUN_002a130c(DAT_003a8254, r);
    r = FUN_002c7a60(0x303);
    if (r < 0)
        FUN_002a130c(DAT_003a8274, r);
    r = FUN_000624e0();
    if (r != 0)
        FUN_002a130c(DAT_003a82a0, r);
    if (self->wave != 0)
        FUN_002a1b24();
    for (unsigned i = 0; i < 2; i++) {
        if (self->bufs[i] != 0) {
            FUN_000104e0(self->bufs[i]);
            self->bufs[i] = 0;
        }
    }
    if (self->unke4 != 0) {
        FUN_000104e0(self->unke4);
        self->unke4 = 0;
    }
    if (self->work_buf != 0) {
        FUN_000104e0(self->work_buf);
        self->work_buf = 0;
    }
    self->unke0 = 0;
    self->started = 0;
    self->ready = 0;
    self->closing = 0;
    return 0;
}
