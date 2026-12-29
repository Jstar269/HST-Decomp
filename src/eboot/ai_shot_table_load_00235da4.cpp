/* HSTMATCH module=EBOOT.BIN start=0x00235da4 end=0x00235fe0 symbol=FUN_00235da4 lang=c++ data=0x002f5198 */
/* Ghidra pseudocode (hstgen.py tag fm7 near miss, wip/ai_shot_table_load_00235da4.cpp) corrected by an AI agent (Claude Code, claude-opus-5-6): written again with the CSV reader of hst/param_csv.h and a vector with clear and push_back; exact match verified; names and types await human review. */
/* LoadAiShotTable: data/common/parameter/AI_Shot.csv; see docs/DATA-TABLES.md. Its string literals (7 strings, 0x002f5198-0x002f5212) are placed with data= (tools/hstdatapool.py). */

#include "hst/param_csv.h"

/* Empty marker argument passed by value to the container helpers. */
struct Tag {
    char c;
};

struct Pair {
    short lo;
    short hi;
};

/* One CSV row as three short pairs (copied as an array): [0] ShotAINo / ShotSituationLimit,
   [1] ShotAllRank / ShotBaseRank, [2] ShotNetRank / ShotFrequency. */
struct Shot {
    Pair p[3];
};

struct List;
extern "C" {
extern const char DAT_002f4a64[];       /* the separator */
void FUN_0008b198(List *, int, Tag);
void FUN_002370b0(List *, const Shot *, Tag);
}

/* Vector of rows. */
struct List {
    Shot *data;
    unsigned size;
    unsigned cap;
    void clear() { FUN_0008b198(this, size, Tag()); }
    void push_back(const Shot &shot)
    {
        if (size < cap) {
            Shot *end = data + size;
            if (end)
                *end = shot;
            ++size;
        } else {
            FUN_002370b0(this, &shot, Tag());
        }
    }
};

enum { TABLE_COUNT = 3, AI_NOS_PER_TABLE = 100 };

extern "C" void FUN_00235da4(List *tables)
{
    for (unsigned i = 0; i < TABLE_COUNT; i++)
        tables[i].clear();
    ParamCsv csv;
    if (ParamCsvOpen(&csv, "data/common/parameter/AI_Shot.csv", 0, 1, DAT_002f4a64)) {
        int rows = ParamCsvRowCount(&csv);
        /* row 0 is the header; each row goes to table ai_no / 100 */
        for (int row = 1; row < rows; row++) {
            Shot shot;
            shot.p[0].lo = ParamCsvGetInt(&csv, row, "ShotAINo");
            shot.p[0].hi = ParamCsvGetInt(&csv, row, "ShotSituationLimit");
            shot.p[2].lo = ParamCsvGetInt(&csv, row, "ShotNetRank");
            shot.p[1].lo = ParamCsvGetInt(&csv, row, "ShotAllRank");
            shot.p[1].hi = ParamCsvGetInt(&csv, row, "ShotBaseRank");
            shot.p[2].hi = ParamCsvGetInt(&csv, row, "ShotFrequency");
            int index = shot.p[0].lo / AI_NOS_PER_TABLE;
            tables[index].push_back(shot);
        }
    }
}
