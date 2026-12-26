/* HSTMATCH module=EBOOT.BIN start=0x001e30a8 end=0x001e3e34 symbol=FUN_001e30a8 lang=c++ rodata=0x002c8c60 */
/* Reconstruction by an AI agent from the disassembly (screen layout from hst/result_screen.h, companion of result_page_fill_001e3e34.cpp); exact match verified; names and types await human review. */
#include "hst/result_screen.h"
#include "hst/result_stats.h"
#include "hst/stat_record.h"

/* A number, or the name of a player. */
struct ResultNumber {
    virtual void v0();
    virtual void Hide(int on);
    char pad004[0xf8 - 4];
    const char *text;                   /* 0xf8 */
    char pad0fc[0x114 - 0xfc];
    unsigned char lead;                 /* 0x114 */
    char pad115[0x138 - 0x115];
    int align;                          /* 0x138 */
};

struct Game {
    char pad000[0x5d9];
    unsigned char teams;                /* 0x5d9 */
};

extern "C" {
extern const int DAT_002c8c20[4];       /* order of the players on the page */
extern const int DAT_002c8c30[4];
extern ResultSetup DAT_003417b8;
float FUN_0000bd2c(float);              /* floorf */
void *FUN_000114c0(void *, int, unsigned);
void FUN_000ffb3c(void *, int);
void FUN_00103628(void *, int);
void FUN_0010d4a8(ResultNumber *);
void FUN_0010f5d4(ResultNumber *, int);
float FUN_001bbe8c(StatRecord *, int);
float FUN_001bc060(int, int, int, int);
void FUN_001bc748(StatRecord *, int);
void FUN_001e3e34(ResultScreen *, int);
Game *FUN_001ee200(void);
MatchStats *FUN_001ee210(void);
}

/* 0 when both are the same to one decimal. */
static inline int Compare(float a, float b)
{
    float x = FUN_0000bd2c(10.0f * a);
    float y = FUN_0000bd2c(10.0f * b);
    if (x == y)
        return 0;
    if (x > y)
        return 1;
    return -1;
}

static inline void Show(ResultRow &row) { FUN_000ffb3c(row.widget, 0); }
static inline void Hide(ResultRow &row) { FUN_000ffb3c(row.widget, 1); }
static inline void SetFrame(ResultRow &row, int n)
{
    ScoreBox *box = (ScoreBox *)row.widget;
    box->unk24 = box->unk28 + n;
}
static inline void SetFirst(ResultRow &row, int n)
{
    int v = row.first + n;
    ScoreBox *box = (ScoreBox *)row.widget;
    box->unk24 = v;
    box->unk28 = v;
}


static inline void SetTime(ResultScreen *self, int time)
{
    ResultCell &hours = self->cellB[57];
    ResultCell &minutes = self->cellB[58];
    ResultCell &seconds = self->cellB[59];
    int h, m, s;
    if (time >= 100 * 60 * 60 * 30 - 30) {
        h = 99;
        m = 59;
        s = 59;
    } else {
        h = time / (60 * 60 * 30);
        time %= 60 * 60 * 30;
        m = time / (60 * 30);
        time %= 60 * 30;
        s = time / 30;
    }
    hours.number->lead = 0;
    minutes.number->lead = 0;
    seconds.number->lead = 0;
    FUN_0010f5d4(hours.number, h);
    FUN_0010f5d4(minutes.number, m);
    FUN_0010f5d4(seconds.number, s);
}

/* Fills the result screen: marks the best values, then the setup of the match, its length and the players. */
extern "C" void FUN_001e30a8(ResultScreen *self, int page)
{
    MatchStats *stats;
    ResultSetup *setup = &DAT_003417b8;
    stats = FUN_001ee210();
    FUN_00103628(self->unk9b4, 0);
    const int *order = setup->mode == 1 ? DAT_002c8c30 : DAT_002c8c20;
    int place[4];                       /* column of every player */
    int first, last;
    if (setup->mode == 1) {
        first = 0;
        last = 3;
        place[0] = 0;
        place[1] = 2;
        place[2] = 1;
        place[3] = 3;
    } else {
        place[0] = 1;
        place[1] = 2;
        place[2] = 0;
        first = 0;
        place[3] = 3;
        last = 1;
    }
    FUN_000114c0(self->best1, 0, sizeof(self->best1));
    FUN_000114c0(self->best2, 0, sizeof(self->best2));
    for (int row = 0; row < 7; row++) {
        switch (row) {
        case 0: {
            int best = 0;
            for (int i = first; i <= last; i++) {
                int v = (int)stats->player[i].serve;
                if (best < v)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if ((int)stats->player[i].serve == best && best != 0)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 1: {
            unsigned best = 0;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].point;
                if (best < v)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].point == best && best != 0)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 2: {
            unsigned best = 0;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].winner;
                if (best < v)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].winner == best && best != 0)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 3: {
            unsigned best = 0;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].ace;
                if (best < v)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].ace == best && best != 0)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 4: {
            unsigned best = 0xffffffff;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].miss;
                if (v < best)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].miss == best)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 5: {
            unsigned best = 0xffffffff;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].fault;
                if (v < best)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].fault == best)
                    self->best1[row][place[i]] = 1;
            }
            break;
        }
        case 6:
            break;
        }
    }
    for (int row = 0; row < 7; row++) {
        switch (row) {
        case 0: {
            float best = 0.0f;
            float rate[4] = {0};
            for (int i = first; i <= last; i++) {
                PlayStats &s = stats->player[i];
                float v = FUN_001bc060(s.hard, s.maru, s.batu, s.sankaku);
                rate[i] = v;
                if (Compare(v, best) > 0)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (0.0f != best && Compare(rate[i], best) == 0)
                    self->best2[row][place[i]] = 1;
            }
            break;
        }
        case 1: {
            float best = 0.0f;
            float rate[4] = {0};
            for (int i = first; i <= last; i++) {
                StatRecord record;
                FUN_001bc748(&record, 0);
                record.unk20 = stats->player[i].fore;
                record.unk34 = stats->player[i].net[2];
                record.unk30 = stats->player[i].net[1];
                float v = FUN_001bbe8c(&record, 1);
                rate[i] = v;
                if (Compare(v, best) > 0)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (0.0f != best && Compare(rate[i], best) == 0)
                    self->best2[row][place[i]] = 1;
            }
            break;
        }
        case 2: {
            unsigned best = 0xffffffff;
            for (int i = first; i <= last; i++) {
                unsigned v = stats->player[i].dive;
                if (v < best)
                    best = v;
            }
            for (int i = first; i <= last; i++) {
                if (stats->player[i].dive == best)
                    self->best2[row][place[i]] = 1;
            }
            break;
        }
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
    }
    SetFirst(self->row[0], setup->sets);
    SetFirst(self->row[2], setup->games);
    ResultRow &tieBreak = self->row[4];
    switch (setup->tieBreak) {
    case 1:
        SetFirst(tieBreak, 1);
        break;
    default:
        SetFirst(tieBreak, 0);
        break;
    }
    FUN_0010f5d4(self->cellB[56].number, stats->rally);
    SetTime(self, stats->time);
    if (setup->mode == 1) {
        SetFirst(self->row[107], 0);
        SetFirst(self->row[108], 1);
        SetFirst(self->row[109], 2);
        SetFirst(self->row[110], 3);
    } else {
        for (int i = 107; i <= 110; i++) {
            ResultRow &team = self->row[i];
            if (i == 108)
                SetFirst(team, 0);
            else if (i == 109)
                SetFirst(team, 2);
        }
    }
    for (int i = 0; i <= 3; i++) {
        ResultNumber *name = self->cellA[i].number;
        name->text = setup->player[order[i]].name;
        name->align = 1;
        FUN_0010d4a8(name);
    }
    for (int i = 95; i <= 98; i++) {
        ResultRow &mark = self->row[i];
        if (FUN_001ee200()->teams) {
            Hide(mark);
        } else {
            unsigned char n = setup->player[order[i - 95]].grade;
            Show(mark);
            SetFrame(mark, n);
        }
    }
    for (int i = 99; i <= 102; i++) {
        ResultRow &mark = self->row[i];
        if (FUN_001ee200()->teams) {
            unsigned char n = setup->player[order[i - 99]].team;
            Show(mark);
            SetFrame(mark, n);
        } else {
            Hide(mark);
        }
    }
    for (int i = 103; i <= 106; i++) {
        ResultRow &mark = self->row[i];
        switch (setup->player[order[i - 103]].unk65) {
        case 1:
            SetFrame(mark, 0);
            break;
        case 2:
            SetFrame(mark, 2);
            break;
        case 3:
            SetFrame(mark, 1);
            break;
        case 4:
            SetFrame(mark, 3);
            break;
        case 5:
            SetFrame(mark, 4);
            break;
        }
    }
    FUN_001e3e34(self, page);
}
