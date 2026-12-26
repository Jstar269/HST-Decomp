/* HSTMATCH module=hstp_trans_main.prx start=0x002ad3ec end=0x002ad710 symbol=FUN_002ad3ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Obj;
struct Heap;
struct Loader;
struct Banner;
struct Gfx;
struct Menu;
struct File;
struct Request { int head[4]; int size; int flags; const char *title; const char *path; };
struct Recv;
extern "C" {
void *FUN_00000bcc(unsigned int size);
void FUN_0001ec44(Recv *self);
void FUN_0001c66c(int *lock, const void *image);
void FUN_0001c73c(int *lock);
void FUN_002ad710(const char *fmt, ...);
Heap *FUN_00104d94(void *self, int size);
void FUN_002a5b84(Heap *h);
File *FUN_000bd5ec(void *self);
void FUN_000bd7d0(File *f);
void FUN_000bdd24(File *f, Request *r);
void FUN_000bd8c0(File *f, Request *r);
Loader *FUN_000c3978(void *self);
void *FUN_00010184(int align, int size);
Banner *FUN_00119e58(void *self, const void *names, int count);
int FUN_001991d4(int id);
const char *FUN_0019b98c(int a, int b, int c);
void *FUN_001a4bcc(Gfx *g, const char *name, int size, void *out);
void FUN_0011fe78(Menu *m, int kind, void *image, int a, int b);
void FUN_00103cd4(int on);
int FUN_002a5dec(const char *id, int flags);
void FUN_00047aa4(int flags);
extern char DAT_003b314c[];
extern int DAT_003eaae0;
extern int DAT_003b7ebc;
extern const char DAT_002f62c0[], DAT_002f6930[], DAT_002f6fa0[];
extern const char DAT_003a8f7c[], DAT_003a8f98[], DAT_003a8fb4[], DAT_003a76d8[], DAT_003a76e8[];
extern const char DAT_003a8f74[];
extern const char DAT_002dbab8[], DAT_002dba8c[], DAT_002dba60[], DAT_002dba54[], DAT_002dba3c[];
extern File *DAT_003e1e04;
extern Gfx *DAT_003eaaac;
extern Menu *DAT_003ea8ec;
}
struct Session {
    int m0; Loader *loader; void *buffer; int m0c; int m10; int min; int max; int m1c; int m20; unsigned char m24; unsigned char m25;
    char pad0[2]; int index; char pad1[0x1ac - 0x2c]; int m1ac; Banner *logo; Heap *heap; char pad2[0x101b8 - 0x1b8]; int m101b8;
    char pad3[0x201bc - 0x101bc]; int m201bc; int m201c0; char work[0x205c4 - 0x201c4];
    void Clear()
    {
        m0 = 0; loader = 0; buffer = 0; m0c = 0; m10 = 0; min = 0x7fffffff; max = 0x7fffffff; m1c = 0; m20 = 0;
        m24 = 0; m25 = 0; index = -1; m1ac = 0; logo = 0; heap = 0; m101b8 = 0; m201bc = 0; m201c0 = 0;
    }
};
struct Recv { void *vtable; char pad[0x38]; Session *session; };
#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_002ad710(DAT_002dba60, txt, DAT_002dba3c, line); for (;;) {} } } while (0)
extern "C" Recv *FUN_002ad3ec(Recv *self)
{
    FUN_0001ec44(self);
    self->vtable = DAT_003b314c;
    self->session = 0;
    switch (DAT_003eaae0) {
    case 0:
        FUN_0001c66c(&DAT_003b7ebc, DAT_002f62c0);
        FUN_002ad710(DAT_003a8f7c);
        break;
    case 2:
        FUN_0001c66c(&DAT_003b7ebc, DAT_002f6930);
        FUN_002ad710(DAT_003a8f98);
        break;
    case 3:
        FUN_0001c66c(&DAT_003b7ebc, DAT_002f6fa0);
        FUN_002ad710(DAT_003a8fb4);
        break;
    }
    Session *s = (Session *)FUN_00000bcc(sizeof(Session));
    if (s) {
        s->Clear();
        void *p = FUN_00000bcc(0x14);
        Heap *h = (Heap *)p;
        if (p)
            h = FUN_00104d94(p, 0x40000);
        s->heap = h;
        FUN_002a5b84(h);
        void *q = FUN_00000bcc(0x288);
        File *f = (File *)q;
        if (q)
            f = FUN_000bd5ec(q);
        DAT_003e1e04 = f;
        FUN_000bd7d0(f);
        Request r;
        FUN_000bdd24(DAT_003e1e04, &r);
        r.size = 0x12000;
        r.flags = 0x4000;
        r.title = DAT_003a76d8;
        r.path = DAT_003a76e8;
        FUN_000bd8c0(DAT_003e1e04, &r);
        void *l = FUN_00000bcc(0x1c);
        Loader *loader = (Loader *)l;
        if (l)
            loader = FUN_000c3978(l);
        s->loader = loader;
        s->buffer = FUN_00010184(0x40, 0x218000);
        void *b = FUN_00000bcc(0x2c);
        Banner *logo = (Banner *)b;
        if (b)
            logo = FUN_00119e58(b, DAT_003a8f74, 2);
        s->logo = logo;
        const char *name = FUN_0019b98c(FUN_001991d4(17), 14, 1);
        FUN_0011fe78(DAT_003ea8ec, 3, FUN_001a4bcc(DAT_003eaaac, name, 0x400, s->work), 0, 0);
        FUN_00103cd4(1);
        int ret = FUN_002a5dec(DAT_002dbab8, 0);
        if (ret < 0)
            FUN_002ad710(DAT_002dba8c, ret);
        HST_ASSERT(ret >= 0, DAT_002dba54, 204);
    }
    self->session = s;
    FUN_0001c73c(&DAT_003b7ebc);
    FUN_00047aa4(0);
    return self;
}
