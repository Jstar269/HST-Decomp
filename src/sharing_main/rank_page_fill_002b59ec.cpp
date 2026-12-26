/* HSTMATCH module=hstp_trans_main.prx start=0x002b59ec end=0x002b5df8 symbol=FUN_002b59ec lang=c++ data=0x003aa0dc */
/* Reconstruction by an AI agent: port of rank_page_fill_002a625c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the rating of each match is also stored in `rate`, which nothing reads afterwards (without it one register differs); the graph's height goes through `Copy(const int &)`, which puts the 143 in .rodata as in the original; `n <= 1` for `n < 2`. */
#include "hst/history_page.h"

enum { GRAPH_SAMPLES = 101, GRAPH_MIN_MATCHES = 10 };

/* One piece of the graph: its four corners. */
struct GraphQuad {
    int x[4];
    int y[4];
};

/* First page of the VS history: the player's rank and the graph of the rating. */
struct RankPage {
    char pad0000[0x78];
    Sprite *sprite[65];                 /* 0x0078 */
    char unk17c;                        /* 0x017c */
    char rate[0x898 - 0x17d];           /* 0x017d */
    GraphQuad quad[GRAPH_SAMPLES - 1];  /* 0x0898 */
    char pad1518[0x1558 - 0x1518];
    bool graph;                         /* 0x1558 shown from ten matches on */
    float sample[GRAPH_SAMPLES];        /* 0x155c */
    int samples;                        /* 0x16f0 */
    float best;                         /* 0x16f4 */
    int rank;                           /* 0x16f8 */
};

struct History;
struct SaveData {
    char pad00000[0x87128];
    char history[1];                    /* 0x87128 */
};

extern "C" {
extern SaveData *DAT_003ea8e8;
extern const char DAT_003aa0d4[];       /* "(%2.2f)" */
extern const int DAT_003a9e48;          /* tile of the lowest rank */
int FUN_002be948(void *history);
float FUN_002be938(void *history);
int FUN_002be950(void *history);
int FUN_002bec5c(void *history);
HistoryEntry *FUN_002bec6c(void *history, int i);
float FUN_002be960(void *history);
int FUN_001ca418(float rate);
int FUN_000143b0(char *out, const char *format, ...);
}

static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline float Clamp(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline short Width(const Sprite *s) { return s->right - s->left; }

static inline void SetTile(Sprite *s, int tile)
{
    s->tile = tile;
    s->shownTile = tile;
}

static inline int Copy(const int &n) { return n; }

/* Fills the page: the rating, the rank's picture and the graph over the last matches. */
extern "C" void FUN_002b59ec(RankPage *self)
{
    void *history = DAT_003ea8e8->history;
    int matches = FUN_002be948(history);
    int n = 0;
    float rate = FUN_002be938(history);
    self->best = Max(rate, 5.0f);

    if (FUN_002be950(history) < GRAPH_SAMPLES) {
        self->sample[n] = 5.0f;
        n++;
    }
    for (int i = FUN_002bec5c(history) - 1; i >= 0; i--) {
        if (FUN_002bec6c(history, i)->rated) {
            float value = rate = FUN_002bec6c(history, i)->player[FUN_002bec6c(history, i)->self].rate;
            if (self->best < value)
                self->best = value;
            self->sample[n] = value;
            n++;
        }
    }
    while (n <= 1) {
        self->sample[n] = FUN_002be938(history);
        n++;
    }
    self->samples = n;
    self->rank = FUN_001ca418(self->best);
    float now = FUN_002be960(history);
    self->best = Max(now, 5.0f);
    self->rank = FUN_001ca418(self->best);
    FUN_000143b0(self->rate, DAT_003aa0d4, self->best);
    int tile = DAT_003a9e48 + self->rank;
    SetTile(self->sprite[3], tile);
    if (matches >= GRAPH_MIN_MATCHES) {
        self->graph = true;
        Sprite *box = self->sprite[6];
        int left = box->left;
        int bottom = box->bottom;
        int width = Width(box) - 3;
        int height = Copy(143);
        float full = 1.0f;
        for (int i = 0; i < self->samples - 1; i++) {
            float now = self->sample[i];
            float next = self->sample[i + 1];
            float from = Clamp(full * now / 12.0f, 0.0f, 1.0f);
            float to = Clamp(full * next / 12.0f, 0.0f, 1.0f);
            int top0 = bottom - (int)(height * from);
            int top1 = bottom - (int)(height * to);
            int x0 = left + width * i / (self->samples - 1);
            int x1 = left + (i + 1) * width / (self->samples - 1);
            if (i == 8)
                x1--;
            else if (i == 9)
                x0--;
            self->quad[i].x[0] = x0;
            self->quad[i].x[1] = x0;
            self->quad[i].x[2] = x1;
            self->quad[i].x[3] = x1;
            self->quad[i].y[0] = top0;
            self->quad[i].y[1] = bottom;
            self->quad[i].y[2] = bottom;
            self->quad[i].y[3] = top1;
        }
    } else {
        self->graph = false;
    }
}
