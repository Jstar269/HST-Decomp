/* HSTMATCH module=EBOOT.BIN start=0x002af0ec end=0x002af1ac symbol=FUN_002af0ec lang=c++ */
/* Reconstruction by an AI agent: port of history_count_results_002be970.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern GlobalSave *DAT_003415a8;
extern int DAT_00302dd8;
}

static inline const int &MinInt(const int &a, const int &b)
{
    return a < b ? a : b;
}

extern "C" void FUN_002af0ec(void *self, int *out_a, int *out_b)
{
    HistoryList *list = &DAT_003415a8->list;
    int n = MinInt(list->count, DAT_00302dd8);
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
