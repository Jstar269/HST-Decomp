/* HSTMATCH module=EBOOT.BIN start=0x001e3e34 end=0x001e4b20 symbol=FUN_001e3e34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (screen layout from hst/result_screen.h); exact match verified; names and types await human review. */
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

extern "C" {
extern const int DAT_002c8c20[4];       /* order of the players on the page */
extern const int DAT_002c8c30[4];
extern const int DAT_002c8c40[4];       /* colours of their marks */
extern const int DAT_002c8c50[4];
extern int DAT_002ec07c;
extern int DAT_002ec080;
extern const char DAT_002ec084[];       /* "serve:%d\n" */
extern const char DAT_002ec090[];       /* "point:%d\n" */
extern const char DAT_002ec09c[];       /* "winner:%d\n" */
extern const char DAT_002ec0a8[];       /* "ace:%d\n" */
extern const char DAT_002ec0b0[];       /* "miss:%d\n" */
extern const char DAT_002ec0bc[];       /* "dfault:%d\n" */
extern const char DAT_002ec0c8[];       /* "net:%f\n" */
extern const char DAT_002ec0d0[];       /* "hard:%f\n" */
extern const char DAT_002ec0dc[];       /* "fore:%f\n" */
extern const char DAT_002ec0e8[];       /* "tobituki:%d\n" */
extern const char DAT_002ec0f8[];       /* "kyori:%d\n" */
extern const char DAT_002ec104[];       /* "maruNum:%d\n" */
extern const char DAT_002ec110[];       /* "batuNum:%d\n" */
extern const char DAT_002ec11c[];       /* "sankakuNum:%d\n" */
extern const char DAT_002ec12c[];       /* "maruRate:%f\n" */
extern const char DAT_002ec13c[];       /* "batuRate:%f\n" */
extern const char DAT_002ec14c[];       /* "sankakuRate:%f\n" */
extern ResultSetup DAT_003417b8;
extern void *DAT_0034a77c;
void FUN_000ffb3c(void *, int);
void FUN_0010f5d4(ResultNumber *, int);
void FUN_0010f9d8(ResultNumber *, float, int);
float FUN_001bbe8c(StatRecord *, int);
float FUN_001bc060(int, int, int, int);
float FUN_001bc13c(StatRecord *, int);
float FUN_001bc3e4(unsigned, unsigned, unsigned);
float FUN_001bc4a8(unsigned, unsigned, unsigned);
float FUN_001bc56c(unsigned, unsigned, unsigned);
void FUN_001bc748(StatRecord *, int);
void FUN_001e2da8(ResultScreen *, int);
void FUN_001e4b20(const char *, ...);
MatchStats *FUN_001ee210(void);
int FUN_0024de88(void *, int, int);
}

static inline PlayStats &Player(MatchStats *stats, const int *order, int n) { return stats->player[order[n]]; }
static inline int At(const int *order, int n) { return order[n]; }
static inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

static inline int Round(float v) { return v > 0.0f ? (int)(0.5f + v) : -(int)(0.5f - v); }
static inline float Round1(float v) { return (float)Round(10.0f * v) / 10.0f; }

static inline void ShowNumber(ResultCell &cell, int v)
{
    cell.number->Hide(0);
    FUN_0010f5d4(cell.number, v);
}

static inline void ShowNumber(ResultCell &cell, float v)
{
    cell.number->Hide(0);
    FUN_0010f9d8(cell.number, v, 0);
}

static inline void Show(ResultRow &row) { FUN_000ffb3c(row.widget, 0); }
static inline void Hide(ResultRow &row) { FUN_000ffb3c(row.widget, 1); }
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
extern "C" void FUN_001e3e34(ResultScreen *self, int page)
{
    ResultSetup *setup = &DAT_003417b8;
    MatchStats *stats = FUN_001ee210();
    const int *order = setup->mode == 1 ? DAT_002c8c30 : DAT_002c8c20;
    const int *marks = setup->mode == 1 ? DAT_002c8c50 : DAT_002c8c40;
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
            FUN_001e4b20(DAT_002ec084, v);
        }
        for (int i = 4; i <= 7; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 4]].point;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec090, v);
        }
        for (int i = 8; i <= 11; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 8]].winner;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec09c, v);
        }
        for (int i = 12; i <= 15; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 12]].ace;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0a8, v);
        }
        for (int i = 16; i <= 19; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 16]].miss;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0b0, v);
        }
        for (int i = 20; i <= 23; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 20]].fault;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0bc, v);
        }
        for (int i = 24; i <= 27; i++) {
            ResultCell &cell = self->cellB[i];
            StatRecord record;
            FUN_001bc748(&record, 0);
            unsigned n = i - 24;
            PlayStats &s = stats->player[order[n]];
            record.unk2c = s.net[0];
            record.unk30 = s.net[1];
            record.unk34 = s.net[2];
            record.unk38 = s.net[3];
            float v = FUN_001bc13c(&record, 1);
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0c8, v);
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
            if (FUN_0024de88(DAT_0034a77c, 1, DAT_003417b8.player[who].hardShots)) {
                PlayStats &s = stats->player[who];
                float v = FUN_001bc060(s.hard, s.maru, s.batu, s.sankaku);
                ShowNumber(cell, v);
                Show(percent);
                Hide(none);
                FUN_001e4b20(DAT_002ec0d0, v);
            } else {
                cell.number->Hide(1);
                Hide(percent);
                Show(none);
            }
        }
        for (int i = 40; i <= 43; i++) {
            ResultCell &cell = self->cellB[i];
            StatRecord record;
            FUN_001bc748(&record, 0);
            unsigned n = i - 40;
            PlayStats &s = stats->player[order[n]];
            record.unk20 = s.fore;
            record.unk34 = s.net[2];
            record.unk30 = s.net[1];
            float v = FUN_001bbe8c(&record, 1);
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0dc, v);
        }
        for (int i = 28; i <= 31; i++) {
            ResultCell &cell = self->cellB[i];
            int v = stats->player[order[i - 28]].dive;
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0e8, v);
        }
        for (int i = 32; i <= 35; i++) {
            ResultCell &cell = self->cellB[i];
            int v = Clamp((int)stats->player[order[i - 32]].distance, DAT_002ec07c, DAT_002ec080);
            ShowNumber(cell, v);
            FUN_001e4b20(DAT_002ec0f8, v);
        }
        float maruRate[4] = {0};
        float batuRate[4] = {0};
        float sankakuRate[4] = {0};
        for (int i = 0; i < 4; i++) {
            int who = order[i];
            FUN_001e4b20(DAT_002ec104, stats->player[who].maru);
            FUN_001e4b20(DAT_002ec110, stats->player[who].batu);
            FUN_001e4b20(DAT_002ec11c, stats->player[who].sankaku);
            maruRate[i] = FUN_001bc3e4(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            maruRate[i] = Round1(maruRate[i]);
            FUN_001e4b20(DAT_002ec12c, maruRate[i]);
            batuRate[i] = FUN_001bc4a8(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            batuRate[i] = Round1(batuRate[i]);
            FUN_001e4b20(DAT_002ec13c, batuRate[i]);
            sankakuRate[i] = FUN_001bc56c(stats->player[who].maru, stats->player[who].batu, stats->player[who].sankaku);
            sankakuRate[i] = Round1(sankakuRate[i]);
            FUN_001e4b20(DAT_002ec14c, sankakuRate[i]);
            if (stats->player[who].sankaku) {
                sankakuRate[i] = 100.0f - (maruRate[i] + batuRate[i]);
                FUN_001e4b20(DAT_002ec14c, sankakuRate[i]);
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
    FUN_001e2da8(self, page);
}
