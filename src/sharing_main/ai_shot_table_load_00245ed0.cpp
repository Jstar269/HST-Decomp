/* HSTMATCH module=hstp_trans_main.prx start=0x00245ed0 end=0x00246144 symbol=FUN_00245ed0 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_table_load_00235da4.cpp from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written again with the CSV reader of hst/param_csv.h and a vector with clear and push_back; exact match verified; names and types await human review. */

#define HST_SHARING_MAIN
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
extern const char DAT_0039d364[];       /* the separator */
extern const char DAT_0039da98[];       /* "data/common/parameter/AI_Shot.csv" */
extern const char DAT_0039dabc[];       /* "ShotAINo" */
extern const char DAT_0039dac8[];       /* "ShotSituationLimit" */
extern const char DAT_0039dadc[];       /* "ShotNetRank" */
extern const char DAT_0039dae8[];       /* "ShotAllRank" */
extern const char DAT_0039daf4[];       /* "ShotBaseRank" */
extern const char DAT_0039db04[];       /* "ShotFrequency" */
extern const char DAT_0039d1b4[], DAT_0039db14[], DAT_0039d1e0[];   /* the assert's format, expression and file */
void FUN_002448c4(const char *, ...);
void FUN_0008c888(List *, int, Tag);
void FUN_00247214(List *, const Shot *, Tag);
}

/* Vector of rows. */
struct List {
    Shot *data;
    unsigned size;
    unsigned cap;
    void clear() { FUN_0008c888(this, size, Tag()); }
    void push_back(const Shot &shot)
    {
        if (size < cap) {
            Shot *end = data + size;
            if (end)
                *end = shot;
            ++size;
        } else {
            FUN_00247214(this, &shot, Tag());
        }
    }
};

/* Assert of the debug build. */
#define ASSERT(c, text, line)                                                  \
    if (!(c)) {                                                                \
        FUN_002448c4(DAT_0039d1b4, text, DAT_0039d1e0, line);                  \
        for (;;)                                                               \
            ;                                                                  \
    }

enum { TABLE_COUNT = 3, AI_NOS_PER_TABLE = 100 };

extern "C" void FUN_00245ed0(List *tables)
{
    for (unsigned i = 0; i < TABLE_COUNT; i++)
        tables[i].clear();
    ParamCsv csv;
    if (ParamCsvOpen(&csv, DAT_0039da98, 0, 1, DAT_0039d364)) {
        int rows = ParamCsvRowCount(&csv);
        /* row 0 is the header; each row goes to table ai_no / 100 */
        for (int row = 1; row < rows; row++) {
            Shot shot;
            shot.p[0].lo = ParamCsvGetInt(&csv, row, DAT_0039dabc);
            shot.p[0].hi = ParamCsvGetInt(&csv, row, DAT_0039dac8);
            shot.p[2].lo = ParamCsvGetInt(&csv, row, DAT_0039dadc);
            shot.p[1].lo = ParamCsvGetInt(&csv, row, DAT_0039dae8);
            shot.p[1].hi = ParamCsvGetInt(&csv, row, DAT_0039daf4);
            shot.p[2].hi = ParamCsvGetInt(&csv, row, DAT_0039db04);
            int index = shot.p[0].lo / AI_NOS_PER_TABLE;
            ASSERT(0 <= index && (unsigned)index < TABLE_COUNT, DAT_0039db14, 890);
            tables[index].push_back(shot);
        }
    }
}
