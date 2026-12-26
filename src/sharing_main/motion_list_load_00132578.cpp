/* HSTMATCH module=hstp_trans_main.prx start=0x00132578 end=0x001329e0 symbol=FUN_00132578 lang=c++ data=0x003818d0 */
/* Reconstruction by an AI agent: port of motion_list_load_00127308.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern MotionEntry *DAT_003e47e8;
extern MotionParam *DAT_003e47ec;
extern int DAT_003e47f0[MOTION_ID_COUNT];
extern const char *const DAT_002d1788[MOTION_ID_COUNT];
extern const void *const DAT_003b0388[];

void FUN_001329f8(void);
void *FUN_00000bcc(unsigned);
void *FUN_00000a90(unsigned);
void *FUN_000008d8(void *, void *(*)(void *), void (*)(void *), int, int);
void FUN_00065884(void *);
void FUN_0008d97c(CsvIndex *);
bool FUN_00066260(MotionCsv *, const char *, int, int, const char *);
int FUN_00065fa4(MotionCsv *);
int FUN_00066700(MotionCsv *, int, const char *);
const char *FUN_00066958(MotionCsv *, int, const char *);
void FUN_000143b0(char *, const char *, ...);
void FUN_00056a58(MotionEntry *, const char *, int);
int FUN_00014934(const char *, const char *);
void *FUN_0005697c(void *);
void FUN_000569f4(void *);
void *FUN_001329e0(void *);
}

inline MotionCsv *NewCsv()
{
    void *p = FUN_00000bcc(sizeof(MotionCsv));
    MotionCsv *csv = (MotionCsv *)p;
    if (p) {
        FUN_00065884(csv);
        *(const void *const **)csv = DAT_003b0388;
        FUN_0008d97c(&csv->rows);
        FUN_0008d97c(&csv->columns);
    }
    return csv;
}

extern "C" void FUN_00132578(const signed char *used, int group)
{
    char path[256];

    FUN_001329f8();
    int bit = 1 << group;
    MotionCsv *common = NewCsv();
    MotionCsv *special = NewCsv();
    if (!FUN_00066260(common, "data/script/motion_list/common.csv", 0, 1, ","))
        return;
    if (!FUN_00066260(special, "data/script/motion_list/special.csv", 0, 1, ","))
        return;
    for (int i = 0; i < MOTION_ID_COUNT; i++)
        DAT_003e47f0[i] = -1;
    DAT_003e47e8 = (MotionEntry *)FUN_000008d8(FUN_00000a90(sizeof(MotionEntry) * MOTION_TABLE_COUNT + 16), FUN_0005697c, FUN_000569f4, sizeof(MotionEntry), MOTION_TABLE_COUNT);
    DAT_003e47ec = (MotionParam *)FUN_000008d8(FUN_00000a90(sizeof(MotionParam) * MOTION_TABLE_COUNT + 16), FUN_001329e0, 0, sizeof(MotionParam), MOTION_TABLE_COUNT);
    for (int row = 1; row < FUN_00065fa4(common); row++) {
        bool load = (bit & used[row - 1]) != 0;
        if (!load)
            load = FUN_00066700(common, row, "autoload") > 0;
        if (load) {
            const char *name = FUN_00066958(common, row, "filename");
            FUN_000143b0(path, "data/lobby/motion/%s.i3m", name);
            FUN_00056a58(&DAT_003e47e8[row - 1], path, 0);
            DAT_003e47ec[row - 1].facial = FUN_00066700(common, row, "facial");
            DAT_003e47ec[row - 1].half = FUN_00066700(common, row, "half");
            DAT_003e47ec[row - 1].blend = FUN_00066700(common, row, "blend");
            for (int i = 0; i < MOTION_ID_COUNT; i++) {
                if (FUN_00014934(name, DAT_002d1788[i]) == 0) {
                    DAT_003e47f0[i] = row - 1;
                    break;
                }
            }
        }
    }
    for (int row = 1; row < FUN_00065fa4(special); row++) {
        int no = FUN_00066700(special, row, "no") + SPECIAL_BASE;
        if (bit & used[no]) {
            const char *name = FUN_00066958(special, row, "filename");
            FUN_000143b0(path, "data/lobby/motion/%s.i3m", name);
            FUN_00056a58(&DAT_003e47e8[no], path, 0);
            DAT_003e47ec[no].facial = FUN_00066700(special, row, "facial");
            DAT_003e47ec[no].half = FUN_00066700(special, row, "half");
        }
    }
    if (special)
        delete special;
    if (common)
        delete common;
}
