/* HSTMATCH module=hstp_trans_main.prx start=0x002be970 end=0x002bea30 symbol=FUN_002be970 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h1, Gemini 4 Neon, high); exact match verified; names and types await human review. */

struct HistoryEntry {
    char pad000[0x124];
    int result;
    char pad128[0x134 - 0x128];
};

struct HistoryList {
    char pad0000[0x9038];
    int count;
    HistoryEntry entries[1];
};

struct GlobalSave {
    char pad00000[0x87128];
    HistoryList list;
};

extern "C" {
extern GlobalSave *DAT_003ea8e8;
extern int DAT_003abef0;
}

static inline const int &MinInt(const int &a, const int &b)
{
    return a < b ? a : b;
}

extern "C" void FUN_002be970(void *self, int *out_a, int *out_b)
{
    HistoryList *list = &DAT_003ea8e8->list;
    int n = MinInt(list->count, DAT_003abef0);
    *out_a = 0;
    *out_b = 0;
    for (int i = 0; i < n; i++) {
        switch (list->entries[i].result) {
        case 3:
        case 4:
        case 5:
            (*out_a)++;
            break;
        default:
            (*out_b)++;
            break;
        }
    }
}
