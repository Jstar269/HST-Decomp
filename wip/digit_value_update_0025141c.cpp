/* HSTMATCH module=EBOOT.BIN start=0x0025141c end=0x00251604 symbol=FUN_0025141c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; NOT exact, 11 of 122 words differ; names and types await human review. */

enum { SCORE_VALUE = 3, SCORE_LIMIT = 4 };

struct ScoreTable {
    signed char score[2][16][6];
    int Get(int first, int index, int kind) const
    {
        unsigned char group = !first;
        return score[group][index][kind];
    }
};

struct Arena {
    char pad00000[0x86c10];
    ScoreTable scores;              /* 0x86c10 */
};

struct DigitPane {
    char pad000[0x304];
    int value;                      /* 0x304 */
    char pad308[0x30c - 0x308];
    int fixed;                      /* 0x30c */
};

extern "C" {
extern unsigned char DAT_002fbef8;
extern unsigned char DAT_002fbef9;
extern int DAT_002fbef4;            /* last value */
extern int DAT_002fcbd0;            /* limits of a chosen value */
extern int DAT_002fcbd4;
extern int DAT_002fcbd8;            /* limits of a fixed value */
extern int DAT_002fcbdc;
extern Arena *DAT_003415a8;
extern int DAT_0034a780;
int FUN_001c7158(void);
void FUN_00250f68(DigitPane *, int value, bool enabled);
}

static inline int Get(int table, int first, int index, int kind)
{
    unsigned char group = !first;
    table = group * 96 + table;
    index *= 6;
    index += table;
    return *(signed char *)(index + kind);
}

inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

/* Limits the chosen value, or shows the fixed one. */
extern "C" void FUN_0025141c(DigitPane *self)
{
    self->fixed = (unsigned char)FUN_001c7158();
    if (!self->fixed) {
        int first = DAT_002fbef8;
        int value = Clamp(self->value, DAT_002fcbd0, DAT_002fcbd4);
        self->value = value;
        DAT_002fbef4 = value;
        int table = (int)&DAT_003415a8->scores;
        int index = DAT_0034a780;
        if (Get(table, first, index, SCORE_LIMIT) >= 0)
            return;
    } else {
        int index = DAT_0034a780;
        int table = (int)&DAT_003415a8->scores;
        int first = DAT_002fbef8;
        int value = Clamp(Get(table, first, index, SCORE_VALUE), DAT_002fcbd8, DAT_002fcbdc);
        if (value >= 0 && !DAT_002fbef9)
            FUN_00250f68(self, value, !DAT_002fbef9 && DAT_002fbef8);
        else
            FUN_00250f68(self, -1, !DAT_002fbef9 && DAT_002fbef8);
    }
}
// 122 of 122 words, 11 differ: the order of the two loads (table, index) in the first arm and the operand order of the row addition in both. The table access is the inline form of FUN_0024e230. (lane small-20261225)
