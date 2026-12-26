/* HSTMATCH module=hstp_trans_main.prx start=0x00205e38 end=0x00206198 symbol=FUN_00205e38 lang=c++ */
/* Reconstruction by an AI agent: port of prize_roll_001f780c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Prize roll: fills the list of prizes that can be won, draws one by weight and hands it out when it is not owned yet. */
struct Prize {
    bool used;                /* 0x00 */
    int start;                /* 0x04 */
    int weight;               /* 0x08 */
    int kind;                 /* 0x0c */
    int index;                /* 0x10 */
};

struct PrizeList {
    Prize entries[128];
    int Total() const
    {
        int total = 0;
        for (int i = 0; i < 128; i++)
            total += entries[i].weight;
        return total;
    }
};

struct State2 {
    unsigned char state;
    unsigned char unk1;
};

struct Records {
    char pad000[0x34c];
    State2 costumes[640];     /* 0x34c */
    unsigned char a[640];     /* 0x84c */
    unsigned char b[640];     /* 0xacc */
    unsigned char c[640];     /* 0xd4c */
    const unsigned char *A(int i) const { if (i >= 0 && i < 640) return &a[i]; return 0; }
    const unsigned char *B(int i) const { if (i >= 0 && i < 640) return &b[i]; return 0; }
    const unsigned char *C(int i) const { if (i >= 0 && i < 640) return &c[i]; return 0; }
    const State2 *Costume(int i) const { if (i >= 0 && i < 640) return &costumes[i]; return 0; }
    int Missing(const Prize &p) const
    {
        int missing = false;
        switch (p.kind) {
        case 1: if (*A(p.index) - 4U > 1) missing = true; break;
        case 2: if (*B(p.index) - 4U > 1) missing = true; break;
        case 3: if (*C(p.index) - 4U > 1) missing = true; break;
        case 4: if (Costume(p.index)->state - 4U > 1) missing = true; break;
        }
        return missing;
    }
};

struct Self {
    char pad000[0x3d4];
    int player;               /* 0x3d4 */
    char pad3d8[0x524 - 0x3d8];
    int unk524;               /* 0x524 */
    char pad528[0x59d - 0x528];
    bool unk59d;              /* 0x59d */
    char pad59e[0x5b1 - 0x59e];
    bool unk5b1;              /* 0x5b1 */
    char pad5b2[0x136c - 0x5b2];
    PrizeList lists[11];      /* 0x136c */
};

struct PlayerInfo { unsigned char rank; char pad001[0x11f]; };

extern "C" {
extern int DAT_003f39a8;
extern unsigned DAT_003ba2c8;
extern PlayerInfo DAT_003eab6c[];
extern unsigned char DAT_003eafb2;
Records *FUN_00177d4c(void);
int FUN_0023bc78(void);
bool FUN_00205d10(Self *, PrizeList *, int, int);
void FUN_002092cc(Self *, int, int, int);
}

static inline int Rank(int i) { return DAT_003eab6c[i].rank; }
static inline int Rand()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

extern "C" void FUN_00205e38(Self *self, int force)
{
    if (force || DAT_003f39a8 == 42 || DAT_003f39a8 == 49) {
        Records *records = FUN_00177d4c();
        bool special = self->unk5b1;
        bool ok = false;
        PrizeList *list = &self->lists[10];
        int rank = Rank(self->player);
        if (special) {
            if (DAT_003eafb2 != 2) {
                list = &self->lists[FUN_0023bc78()];
                ok = FUN_00205d10(self, list, rank, self->unk524);
            }
        } else {
            ok = FUN_00205d10(self, list, rank, self->unk524);
        }
        if (ok) {
            int total = list->Total();
            int roll = Rand() % total;
            if (force)
                roll = 0;
            for (int i = 0; i < 128; i++) {
                Prize &p = list->entries[i];
                if (p.used && p.start <= roll && roll < p.start + p.weight && records->Missing(p)) {
                    FUN_002092cc(self, p.kind, p.index, 1);
                    self->unk59d = true;
                }
            }
        }
    }
}
