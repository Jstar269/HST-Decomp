/* HSTMATCH module=hstp_trans_main.prx start=0x0008b55c end=0x0008b870 symbol=FUN_0008b55c lang=c99 */
/* Reconstruction by an AI agent: port of seq_wait_00089e9c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Cfg {
    char pad[0xa0];
    unsigned fa0;
    unsigned fa4;
};

struct Net {
    char pad[0x8c];
    int mode;
    char pad90[0x128 - 0x90];
    int slot;
};

struct Flags {
    char pad[0x8b];
    signed char lo : 2;
    signed char busy : 2;
};

struct Player {
    char pad[0x5bc];
    void *f5bc;
};

struct Seq {
    char pad[0x40];
    int next;
    int step;
    int timer;
    char pad4c[0x6c - 0x4c];
    int f6c;
    struct Player *players[4];
    char pad80[0xa8 - 0x80];
    void *fa8;
};

extern struct Cfg *DAT_003e1e84;
extern struct Net *DAT_003e95c4;
extern struct Flags *DAT_003751d4;
extern int DAT_00378498;
extern int DAT_0037849c;
extern int DAT_003784a0;
extern int DAT_003784a4;
extern int DAT_003784a8;
extern int DAT_003784ac;
extern unsigned char DAT_003e19f8;

extern int FUN_000e3144(struct Cfg *);
extern void FUN_0008c1d0(struct Seq *);
extern int FUN_0008bdec(struct Seq *, int);
extern void FUN_0008c400(struct Seq *);
extern int FUN_0008c498(struct Seq *);
extern int FUN_001c318c(void *);
extern void FUN_0001f4a0(struct Seq *, int, int, int);
extern int FUN_000b67dc(struct Player *);
extern int FUN_00095a24(void *, int);

static inline int SlotOf(struct Net *n)
{
    return n->mode == 2 ? n->slot : -1;
}

void FUN_0008b55c(struct Seq *o)
{
    int wait = FUN_000e3144(DAT_003e1e84) ? DAT_003784a0 : DAT_0037849c;
    int hold;
    if (FUN_000e3144(DAT_003e1e84))
        hold = DAT_003784ac;
    else {
        struct Cfg *c = DAT_003e1e84;
        if (c->fa4 == 0 || c->fa4 == 1 || c->fa0 < 2)
            hold = DAT_003784a8;
        else
            hold = DAT_003784a4;
    }
    FUN_0008c1d0(o);
    if (!FUN_000e3144(DAT_003e1e84) && FUN_0008bdec(o, 0))
        return;
    switch (o->step) {
    case 0:
        o->timer = 0;
        o->step++;
        break;
    case 1: {
        int t = o->timer + 1;
        int lt = t < DAT_00378498;
        o->timer = t;
        if (!lt && FUN_001c318c(o->fa8) == 0) {
            FUN_0001f4a0(o, 21, 0, 0);
            o->step++;
            break;
        }
        if (o->timer >= hold && DAT_003751d4->busy == 0)
            o->step++;
    }
    case 2: {
        struct Net *n = DAT_003e95c4;
        int ok = 0;
        if (n->mode == 2) {
            int s = SlotOf(n);
            if (s >= 0 && (unsigned)s < 4) {
                if (FUN_000b67dc(o->players[s]) && FUN_00095a24((o->players[s])->f5bc, -1))
                    ok = 1;
            }
        }
        if (!ok) {
            int t = o->timer + 1;
            o->timer = t;
            if ((t < wait || FUN_001c318c(o->fa8) != 0) && (o->timer < hold || DAT_003751d4->busy != 0))
                break;
        }
        o->step++;
        break;
    }
    case 3:
        if (FUN_000e3144(DAT_003e1e84))
            o->next = 9;
        else {
            FUN_0008c400(o);
            if (FUN_0008c498(o)) {
                if (DAT_003e1e84->fa4 < 2)
                    o->next = 8;
                else
                    o->next = 4;
            }
        }
        break;
    }
    if (DAT_003e19f8 != 0 && o->f6c > 0)
        o->f6c--;
}
