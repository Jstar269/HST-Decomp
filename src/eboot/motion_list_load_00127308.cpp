/* HSTMATCH module=EBOOT.BIN start=0x00127308 end=0x00127770 symbol=FUN_00127308 lang=c++ data=0x002da850 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Loads the lobby motions a player set needs: common.csv lists the shared motions, special.csv the ones behind them;
   a row is read when the group's bit is set in `used` or the row says "autoload". */
#include "hst/motion_obj.h"

#define MOTION_ID_COUNT 49
#define SPECIAL_BASE 200        /* first motion number of special.csv */

struct CsvIndex {
    int w[4];
};

struct MotionCsv {
    virtual ~MotionCsv();
    char pad04[0xc];
    CsvIndex rows;              /* 0x10 */
    CsvIndex columns;           /* 0x20 */
};

struct MotionParam {
    char facial;
    char half;
    char blend;
};

extern "C" {
extern MotionEntry *DAT_0033b4a8;
extern MotionParam *DAT_0033b4ac;
extern int DAT_0033b4b0[MOTION_ID_COUNT];
extern const char *const DAT_002c13a8[MOTION_ID_COUNT];
extern const void *const DAT_003070bc[];

void FUN_00127788(void);
void *FUN_00000bcc(unsigned);
void *FUN_00000a90(unsigned);
void *FUN_000008d8(void *, void *(*)(void *), void (*)(void *), int, int);
void FUN_000649c0(void *);
void FUN_0008c230(CsvIndex *);
bool FUN_000651b8(MotionCsv *, const char *, int, int, const char *);
int FUN_000650e0(MotionCsv *);
int FUN_00065554(MotionCsv *, int, const char *);
const char *FUN_0006569c(MotionCsv *, int, const char *);
void FUN_000143b0(char *, const char *, ...);
void FUN_00055eac(MotionEntry *, const char *, int);
int FUN_00014934(const char *, const char *);
void *FUN_00055dd0(void *);
void FUN_00055e48(void *);
void *FUN_00127770(void *);
}

inline MotionCsv *NewCsv()
{
    void *p = FUN_00000bcc(sizeof(MotionCsv));
    MotionCsv *csv = (MotionCsv *)p;
    if (p) {
        FUN_000649c0(csv);
        *(const void *const **)csv = DAT_003070bc;
        FUN_0008c230(&csv->rows);
        FUN_0008c230(&csv->columns);
    }
    return csv;
}

extern "C" void FUN_00127308(const signed char *used, int group)
{
    char path[256];

    FUN_00127788();
    int bit = 1 << group;
    MotionCsv *common = NewCsv();
    MotionCsv *special = NewCsv();
    if (!FUN_000651b8(common, "data/script/motion_list/common.csv", 0, 1, ","))
        return;
    if (!FUN_000651b8(special, "data/script/motion_list/special.csv", 0, 1, ","))
        return;
    for (int i = 0; i < MOTION_ID_COUNT; i++)
        DAT_0033b4b0[i] = -1;
    DAT_0033b4a8 = (MotionEntry *)FUN_000008d8(FUN_00000a90(sizeof(MotionEntry) * MOTION_TABLE_COUNT + 16), FUN_00055dd0, FUN_00055e48, sizeof(MotionEntry), MOTION_TABLE_COUNT);
    DAT_0033b4ac = (MotionParam *)FUN_000008d8(FUN_00000a90(sizeof(MotionParam) * MOTION_TABLE_COUNT + 16), FUN_00127770, 0, sizeof(MotionParam), MOTION_TABLE_COUNT);
    for (int row = 1; row < FUN_000650e0(common); row++) {
        bool load = (bit & used[row - 1]) != 0;
        if (!load)
            load = FUN_00065554(common, row, "autoload") > 0;
        if (load) {
            const char *name = FUN_0006569c(common, row, "filename");
            FUN_000143b0(path, "data/lobby/motion/%s.i3m", name);
            FUN_00055eac(&DAT_0033b4a8[row - 1], path, 0);
            DAT_0033b4ac[row - 1].facial = FUN_00065554(common, row, "facial");
            DAT_0033b4ac[row - 1].half = FUN_00065554(common, row, "half");
            DAT_0033b4ac[row - 1].blend = FUN_00065554(common, row, "blend");
            for (int i = 0; i < MOTION_ID_COUNT; i++) {
                if (FUN_00014934(name, DAT_002c13a8[i]) == 0) {
                    DAT_0033b4b0[i] = row - 1;
                    break;
                }
            }
        }
    }
    for (int row = 1; row < FUN_000650e0(special); row++) {
        int no = FUN_00065554(special, row, "no") + SPECIAL_BASE;
        if (bit & used[no]) {
            const char *name = FUN_0006569c(special, row, "filename");
            FUN_000143b0(path, "data/lobby/motion/%s.i3m", name);
            FUN_00055eac(&DAT_0033b4a8[no], path, 0);
            DAT_0033b4ac[no].facial = FUN_00065554(special, row, "facial");
            DAT_0033b4ac[no].half = FUN_00065554(special, row, "half");
        }
    }
    if (special)
        delete special;
    if (common)
        delete common;
}
