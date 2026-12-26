/* HSTMATCH module=hstp_trans_main.prx start=0x000c053c end=0x000c08c8 symbol=FUN_000c053c lang=c++ helpers=FUN_000bd6f0@0x000bd6f0-0x000bd71c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */

struct Hdr {
    int type;
    int len;
    int f8;
    int fC;
};

struct Msg4 {
    int type;
    int len;
    int f8;
    int fC;
    Msg4(int t) : type(t) {}
};

struct Msg : Msg4 {
    int idx;
    Msg(int t) : Msg4(t) {}
};

struct Rx {
    int f0;
    void *f4;
    void *f8;
    int size;
    unsigned char done;
};

struct Handler {
    void (*fn)(void *, unsigned);
};

struct Net {
    char pad0[0x10];
    unsigned short port;
    char pad12[0x28 - 0x12];
    int state;
    char pad2c[0x17c - 0x2c];
    int link;
    char *buf;
    char pad184[0x190 - 0x184];
    int mode;
    int prev_mode;
    char pad198[0x1dc - 0x198];
    Rx *rx[16];
    unsigned char seen[0x26c - 0x21c];
    void *queue;
    Handler *handler;
    char pad274[0x27c - 0x274];
    int id_lo;
    int id_hi;
};

struct Glob {
    char pad[0x38];
    char f38[4];
};

extern Glob *DAT_003e1e04;
extern char DAT_0037bd20[];
extern char DAT_0037bd34[];
extern char DAT_0037bd74[];
extern const char DAT_0037b7e4[];
extern const char DAT_0037b810[];
extern const char DAT_0037b818[];

extern "C" {
unsigned FUN_00131b34(void *);
void FUN_00131b28(void *, void *, int);
void FUN_00131af4(void *, char *, int *);
void FUN_00011090(void *, const void *, int);
void FUN_000bfe40(Net *, char *);
unsigned char FUN_000c0fbc(Glob *, char *, int, int, int);
static void FUN_000bd6f0(...) {}
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000bd6f0(DAT_0037b7e4, txt, DAT_0037b818, line); for (;;) {} } } while (0)

static inline int Accept(Net *s, const Msg4 &m)
{
    int r = s->id_hi == m.fC;
    if (r) r = s->id_lo == m.f8;
    return r;
}

static inline void SetState(Net *s, int st)
{
    s->prev_mode = s->mode;
    s->mode = 0;
    s->state = st;
    switch (s->state) {
    case 4:
    case 8:
        s->link = FUN_000c0fbc(DAT_003e1e04, DAT_003e1e04->f38, s->port, 1444, 0);
        break;
    case 10:
        HST_ASSERT(false, DAT_0037b810, 313);
        break;
    }
}

extern "C" void FUN_000c053c(Net *s)
{
    if (s->link < 0)
        return;
    for (;;) {
        if (s->queue == 0)
            return;
        unsigned n = FUN_00131b34(s->queue);
        if (n < 16)
            return;
        int len;
        Hdr hdr;
        FUN_00131b28(s->queue, &hdr, 16);
        if ((int)n < hdr.len)
            return;
        len = hdr.len;
        FUN_00131af4(s->queue, s->buf, &len);
        switch (hdr.type) {
        case 0:
            if (s->state == 8) {
                Msg m(0);
                FUN_00011090(&m, s->buf, 20);
                if (Accept(s, m))
                    FUN_000bfe40(s, s->buf);
            }
            break;
        case 3: {
            Msg m(3);
            FUN_00011090(&m, s->buf, 20);
            if (Accept(s, m))
                s->seen[m.idx] = 1;
            break;
        }
        case 4: {
            Msg4 m(4);
            FUN_00011090(&m, s->buf, 16);
            if (Accept(s, m)) {
                FUN_000bd6f0(DAT_0037bd20);
                SetState(s, 11);
            }
            break;
        }
        case 5: {
            Msg m(5);
            char *buf = s->buf;
            FUN_00011090(&m, buf, 20);
            Rx *r = s->rx[m.idx];
            if (r != 0 && Accept(s, m)) {
                if (r->f8 != 0) {
                    const int &size = m.len - 20;
                    if (size == r->size) {
                        FUN_00011090(r->f8, buf + 20, m.len - 20);
                        s->rx[m.idx]->done = 1;
                    } else
                        FUN_000bd6f0(DAT_0037bd34, m.len - 20, r->size);
                } else if (r->f4 != 0) {
                    const int &size = m.len - 20;
                    if (size == r->size) {
                        FUN_00011090(r->f4, buf + 20, m.len - 20);
                        s->rx[m.idx]->done = 1;
                    } else
                        FUN_000bd6f0(DAT_0037bd34, m.len - 20, r->size);
                }
            }
            break;
        }
        default:
            if (s->handler != 0)
                s->handler->fn(s->buf, hdr.len);
            FUN_000bd6f0(DAT_0037bd74);
            break;
        }
    }
}
