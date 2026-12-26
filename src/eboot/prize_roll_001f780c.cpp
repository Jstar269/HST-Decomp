/* HSTMATCH module=EBOOT.BIN start=0x001f780c end=0x001f7b6c symbol=FUN_001f780c lang=c++ */
/* Clone of src/sharing_main/prize_roll_00205e38.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15); exact match verified; names and types await human review. */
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
extern int DAT_0034a678;
extern unsigned DAT_00310fc8;
extern PlayerInfo DAT_00341834[];
extern unsigned char DAT_00341c7a;
Records *FUN_0016bb88(void);
int FUN_0022c1c4(void);
bool FUN_001f76e4(Self *, PrizeList *, int, int);
void FUN_001fabb4(Self *, int, int, int);
}

static inline int Rank(int i) { return DAT_00341834[i].rank; }
static inline int Rand()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}

extern "C" void FUN_001f780c(Self *self, int force)
{
    if (force || DAT_0034a678 == 42 || DAT_0034a678 == 49) {
        Records *records = FUN_0016bb88();
        bool special = self->unk5b1;
        bool ok = false;
        PrizeList *list = &self->lists[10];
        int rank = Rank(self->player);
        if (special) {
            if (DAT_00341c7a != 2) {
                list = &self->lists[FUN_0022c1c4()];
                ok = FUN_001f76e4(self, list, rank, self->unk524);
            }
        } else {
            ok = FUN_001f76e4(self, list, rank, self->unk524);
        }
        if (ok) {
            int total = list->Total();
            int roll = Rand() % total;
            if (force)
                roll = 0;
            for (int i = 0; i < 128; i++) {
                Prize &p = list->entries[i];
                if (p.used && p.start <= roll && roll < p.start + p.weight && records->Missing(p)) {
                    FUN_001fabb4(self, p.kind, p.index, 1);
                    self->unk59d = true;
                }
            }
        }
    }
}
