/* HSTMATCH module=hstp_trans_main.prx start=0x001f2088 end=0x001f2d64 symbol=FUN_001f2088 lang=c++ helpers=FUN_001eb3b8@0x001eb3b8-0x001eb3e4 */
/* Reconstruction by an AI agent: port of result_page_fill_001e3e34.cpp from the other module, addresses taken from the disassembly; the log stub is a static of the same file; exact match verified; names and types await human review. */
#include "hst/result_screen.h"
#include "hst/result_stats.h"
#include "hst/stat_record.h"

/* Part of a page that can be hidden. */
struct ResultSwitch {
    virtual void v0();
    virtual void Hide(int on);
};

struct ResultNumber {
    virtual void v0();
    virtual void Hide(int on);
};

/* Log stub of the same file (placed by helpers=). */
extern "C" {
static void FUN_001eb3b8(...)
{
}
}

extern "C" {
extern const int DAT_002d9060[4];       /* order of the players on the page */
extern const int DAT_002d9070[4];
extern const int DAT_002d9080[4];       /* colours of their marks */
extern const int DAT_002d9090[4];
extern int DAT_00393f94;
extern int DAT_00393f98;
extern const char DAT_00393f9c[];       /* "serve:%d\n" */
extern const char DAT_00393fa8[];       /* "point:%d\n" */
extern const char DAT_00393fb4[];       /* "winner:%d\n" */
extern const char DAT_00393fc0[];       /* "ace:%d\n" */
extern const char DAT_00393fc8[];       /* "miss:%d\n" */
extern const char DAT_00393fd4[];       /* "dfault:%d\n" */
extern const char DAT_00393fe0[];       /* "net:%f\n" */
extern const char DAT_00393fe8[];       /* "hard:%f\n" */
extern const char DAT_00393ff4[];       /* "fore:%f\n" */
extern const char DAT_00394000[];       /* "tobituki:%d\n" */
extern const char DAT_00394010[];       /* "kyori:%d\n" */
extern const char DAT_0039401c[];       /* "maruNum:%d\n" */
extern const char DAT_00394028[];       /* "batuNum:%d\n" */
extern const char DAT_00394034[];       /* "sankakuNum:%d\n" */
extern const char DAT_00394044[];       /* "maruRate:%f\n" */
extern const char DAT_00394054[];       /* "batuRate:%f\n" */
extern const char DAT_00394064[];       /* "sankakuRate:%f\n" */
extern ResultSetup DAT_003eaaf0;
extern void *DAT_003f3aac;
void FUN_00105470(void *, int);
void FUN_00116fd4(ResultNumber *, int);
void FUN_001177b4(ResultNumber *, float, int);
float FUN_001c9c74(StatRecord *, int);
float FUN_001c9e48(int, int, int, int);
float FUN_001c9f24(StatRecord *, int);
float FUN_001ca1cc(unsigned, unsigned, unsigned);
float FUN_001ca290(unsigned, unsigned, unsigned);
float FUN_001ca354(unsigned, unsigned, unsigned);
void FUN_001ca530(StatRecord *, int);
void FUN_001f0ffc(ResultScreen *, int);
MatchStats *FUN_001fc5d8(void);
int FUN_0025e0c0(void *, int, int);
}

static inline PlayStats &Player(MatchStats *stats, const int *order, int n) { return stats->player[order[n]]; }
static inline int At(const int *order, int n) { return order[n]; }
static inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

static inline int Round(float v) { return v > 0.0f ? (int)(0.5f + v) : -(int)(0.5f - v); }
static inline float Round1(float v) { return (float)Round(10.0f * v) / 10.0f; }

static inline void ShowNumber(ResultCell &cell, int v)
{
    cell.number->Hide(0);
    FUN_00116fd4(cell.number, v);
}

static inline void ShowNumber(ResultCell &cell, float v)
{
    cell.number->Hide(0);
    FUN_001177b4(cell.number, v, 0);
}

static inline void Show(ResultRow &row) { FUN_00105470(row.widget, 0); }
static inline void Hide(ResultRow &row) { FUN_00105470(row.widget, 1); }
static inline void SetFrame(ResultRow &row, int n)
{
    ScoreBox *box = (ScoreBox *)row.widget;
    box->unk24 = box->unk28 + n;
}

static inline void ShowMarks(ResultScreen *self, const int (*best)[4], const int *marks)
{
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 4; j++) {
            ResultRow &mark = self->row[67 + i + 7 * j];
            if (best[i][j]) {
                Show(mark);
                SetFrame(mark, marks[j]);
            } else {
                Hide(mark);
            }
        }
    }
}

/* Fills the numbers of a page of the result screen. */
extern "C" void FUN_001f2088(ResultScreen *self, int page)
{
    ResultSetup *setup = &DAT_003eaaf0;
    MatchStats *stats = FUN_001fc5d8();
    const int *order = setup->mode == 1 ? DAT_002d9070 : DAT_002d9060;
    const int *marks = setup->mode == 1 ? DAT_002d9090 : DAT_002d9080;
    switch (page) {
    case 1:
        self->page2->Hide(0);
        self->page1->Hide(1);
        break;
    case 2:
        self->page2->Hide(1);
        self->page1->Hide(0);
        break;
    }
    switch (page) {
    case 1:
        for (int i = 0; i <= 3; i++) {
            ResultCell &cell = self->cellB[i];
            int v = (int)stats->player[order[i]].serve;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393f9c, v);
        }
        for (int i = 4; i <= 7; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 4]].point;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fa8, v);
        }
        for (int i = 8; i <= 11; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 8]].winner;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fb4, v);
        }
        for (int i = 12; i <= 15; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 12]].ace;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fc0, v);
        }
        for (int i = 16; i <= 19; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 16]].miss;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fc8, v);
        }
        for (int i = 20; i <= 23; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 20]].fault;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fd4, v);
        }
        for (int i = 24; i <= 27; i++) {
            ResultCell &cell = self->cellB[i];
            StatRecord record;
            FUN_001ca530(&record, 0);
            unsigned n = i - 24;
            PlayStats &s = stats->player[order[n]];
            record.unk2c = s.net[0];
            record.unk30 = s.net[1];
            record.unk34 = s.net[2];
            record.unk38 = s.net[3];
            float v = FUN_001c9f24(&record, 1);
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393fe0, v);
        }
        ShowMarks(self, self->best1, marks);
        break;
    case 2:
        for (int i = 36; i <= 39; i++) {
            int n = i - 36;
            ResultRow &none = self->row[n + 35];
            ResultRow &percent = self->row[n + 39];
            const int &who = order[n];
            ResultCell &cell = self->cellB[i];
            if (FUN_0025e0c0(DAT_003f3aac, 1, DAT_003eaaf0.player[who].hardShots)) {
                PlayStats &s = stats->player[who];
                float v = FUN_001c9e48(s.hard, s.maru, s.batu, s.sankaku);
                ShowNumber(cell, v);
                Show(percent);
                Hide(none);
                FUN_001eb3b8(DAT_00393fe8, v);
            } else {
                cell.number->Hide(1);
                Hide(percent);
                Show(none);
            }
        }
        for (int i = 40; i <= 43; i++) {
            ResultCell &cell = self->cellB[i];
            StatRecord record;
            FUN_001ca530(&record, 0);
            unsigned n = i - 40;
            PlayStats &s = stats->player[order[n]];
            record.unk20 = s.fore;
            record.unk34 = s.net[2];
            record.unk30 = s.net[1];
            float v = FUN_001c9c74(&record, 1);
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00393ff4, v);
        }
        for (int i = 28; i <= 31; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 28]].dive;
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00394000, v);
        }
        for (int i = 32; i <= 35; i++) {
            ResultCell &cell = self->cellB[i];
            int v = Clamp((int)stats->player[order[i - 32]].distance, DAT_00393f94, DAT_00393f98);
            ShowNumber(cell, v);
            FUN_001eb3b8(DAT_00394010, v);
        }
        float maruRate[4] = {0};
        float batuRate[4] = {0};
        float sankakuRate[4] = {0};
        for (int i = 0; i < 4; i++) {
            int who = order[i];
            FUN_001eb3b8(DAT_0039401c, stats->player[who].maru);
            FUN_001eb3b8(DAT_00394028, stats->player[who].batu);
            FUN_001eb3b8(DAT_00394034, stats->player[who].sankaku);
            maruRate[i] = FUN_001ca1cc(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            maruRate[i] = Round1(maruRate[i]);
            FUN_001eb3b8(DAT_00394044, maruRate[i]);
            batuRate[i] = FUN_001ca290(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            batuRate[i] = Round1(batuRate[i]);
            FUN_001eb3b8(DAT_00394054, batuRate[i]);
            sankakuRate[i] = FUN_001ca354(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            sankakuRate[i] = Round1(sankakuRate[i]);
            FUN_001eb3b8(DAT_00394064, sankakuRate[i]);
            if (stats->player[who].sankaku) {
                sankakuRate[i] = 100.0f - (maruRate[i] + batuRate[i]);
                FUN_001eb3b8(DAT_00394064, sankakuRate[i]);
            }
        }
        for (int i = 44; i <= 47; i++) {
            ResultCell &cell = self->cellB[i];
            float v = maruRate[i - 44];
            ShowNumber(cell, v);
        }
        for (int i = 48; i <= 51; i++) {
            ResultCell &cell = self->cellB[i];
            float v = batuRate[i - 48];
            ShowNumber(cell, v);
        }
        for (int i = 52; i <= 55; i++) {
            ResultCell &cell = self->cellB[i];
            float v = sankakuRate[i - 52];
            ShowNumber(cell, v);
        }
        ShowMarks(self, self->best2, marks);
        break;
    }
    FUN_001f0ffc(self, page);
}
