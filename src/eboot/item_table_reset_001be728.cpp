/* HSTMATCH module=EBOOT.BIN start=0x001be728 end=0x001be968 symbol=FUN_001be728 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern int DAT_002e9d28, DAT_002e9d2c;
extern int DAT_002e9d30, DAT_002e9d34;
extern int DAT_002e9d40, DAT_002e9d44;
void FUN_001bbd30(RecordEntry *, int, int);
int FUN_002acd28(int);
}
inline int Clamp(int value, const int &low, const int &high)
{
    return value < low ? low : !(value > high) ? value : high;
}
extern "C" void FUN_001be728(ItemTable *self, bool full)
{
    if (full) {
        Rank rank = RANK_LAST;
        self->rank = rank < DAT_002e9d30 ? Rank(DAT_002e9d30) : !(rank > DAT_002e9d34) ? rank : Rank(DAT_002e9d34);
        self->money = MONEY_FULL;
        self->money = Clamp(self->money, DAT_002e9d28, DAT_002e9d2c);
        for (int i = 0; i < RECORDS; i++) {
            if (FUN_002acd28(i))
                FUN_001bbd30(&self->records[i], 4, 1);
        }
        self->invitations = Clamp(INVITATIONS_FULL, DAT_002e9d40, DAT_002e9d44);
    } else {
        Rank rank = RANK_FIRST;
        self->rank = rank < DAT_002e9d30 ? Rank(DAT_002e9d30) : !(rank > DAT_002e9d34) ? rank : Rank(DAT_002e9d34);
        self->money = 0;
        self->money = Clamp(self->money, DAT_002e9d28, DAT_002e9d2c);
        for (int i = 0; i < RECORDS; i++)
            FUN_001bbd30(&self->records[i], 0, 0);
        self->invitations = Clamp(0, DAT_002e9d40, DAT_002e9d44);
    }
}
