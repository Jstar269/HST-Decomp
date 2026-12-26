/* HSTMATCH module=hstp_trans_main.prx start=0x001cc47c end=0x001cc6bc symbol=FUN_001cc47c lang=c++ */
/* Reconstruction by an AI agent: port of item_table_reset_001be728.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Sets the item table to everything (full) or to an empty start: the money, the rank, the invitations and the records. */
enum { RECORDS = 40, MONEY_FULL = 9999999, INVITATIONS_FULL = 99 };
enum Rank { RANK_FIRST = 0, RANK_LAST = 16 };

struct RecordEntry {
    unsigned char mode;             /* 0x00 */
    char pad01[0x14 - 0x01];
};
struct ItemTable {
    int money;                      /* 0x0000 */
    char pad0004[0x1020 - 0x0004];
    int invitations;                /* 0x1020 */
    char pad1024[0x1054 - 0x1024];
    int rank;                       /* 0x1054 */
    RecordEntry records[RECORDS];   /* 0x1058 */
};

extern "C" {
extern int DAT_003918f0, DAT_003918f4;
extern int DAT_003918f8, DAT_003918fc;
extern int DAT_00391908, DAT_0039190c;
void FUN_001c9b18(RecordEntry *, int, int);
int FUN_002bc4e4(int);
}
inline int Clamp(int value, const int &low, const int &high)
{
    return value < low ? low : !(value > high) ? value : high;
}
extern "C" void FUN_001cc47c(ItemTable *self, bool full)
{
    if (full) {
        Rank rank = RANK_LAST;
        self->rank = rank < DAT_003918f8 ? Rank(DAT_003918f8) : !(rank > DAT_003918fc) ? rank : Rank(DAT_003918fc);
        self->money = MONEY_FULL;
        self->money = Clamp(self->money, DAT_003918f0, DAT_003918f4);
        for (int i = 0; i < RECORDS; i++) {
            if (FUN_002bc4e4(i))
                FUN_001c9b18(&self->records[i], 4, 1);
        }
        self->invitations = Clamp(INVITATIONS_FULL, DAT_00391908, DAT_0039190c);
    } else {
        Rank rank = RANK_FIRST;
        self->rank = rank < DAT_003918f8 ? Rank(DAT_003918f8) : !(rank > DAT_003918fc) ? rank : Rank(DAT_003918fc);
        self->money = 0;
        self->money = Clamp(self->money, DAT_003918f0, DAT_003918f4);
        for (int i = 0; i < RECORDS; i++)
            FUN_001c9b18(&self->records[i], 0, 0);
        self->invitations = Clamp(0, DAT_00391908, DAT_0039190c);
    }
}
