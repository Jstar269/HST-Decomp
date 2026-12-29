/* HSTMATCH module=hstp_trans_main.prx start=0x00206590 end=0x00206ee4 symbol=FUN_00206590 lang=c++ rodata=0x002d95c8 helpers=FUN_001469e0@0x001469e0-0x00146eb4,FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of calc_win_score_001f7f64.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Result of a match: which player won and how clearly (CalcWin), and the points out of 100 for both players (CalcScore).
   The points lie between two rows of the settings table, at a place that the values of the single games give. */
#include "hst/ground_dim.h"

enum { MAX_GAMES = 50, GAME_VALUE = 3, FULL_SCORE = 100 };

/* How clearly the match was won, from the side of the player: 0 to 2 lost, 3 to 5 won. */
enum { RESULT_LOST_CLEARLY, RESULT_LOST, RESULT_LOST_BARELY, RESULT_WON_BARELY, RESULT_WON, RESULT_WON_CLEARLY, RESULT_NUM };

struct MatchSetup {
    char pad00[0xb8];
    int sets[2];                /* 0xb8 sets won by each side */
};

struct MatchResult {
    char pad000[0x25c];
    char win[2][80];            /* 0x25c 1 for a game that side won */
    char value[2][80];          /* 0x2fc */
    char pad39c[0x3dc - 0x39c];
    int my;                     /* 0x3dc */
    int rival;                  /* 0x3e0 */
    char pad3e4[0x521 - 0x3e4];
    bool won;                   /* 0x521 */
    char pad522[2];
    int result;                 /* 0x524 RESULT_* */
    int results[2];             /* 0x528 */
    int pad530;
    int score[2];               /* 0x534 */
    char pad53c[0x548 - 0x53c];
    int games;                  /* 0x548 */
    int rate[2];                /* 0x54c share of the games won, in percent */
    float place;                /* 0x554 "yuragi" */
    char pad558[0x590 - 0x558];
    int fixed;                  /* 0x590 1 to 3: a win of a given kind, whatever the games say */
    char pad594[0x5ae - 0x594];
    bool walkover;              /* 0x5ae */

    int Result() const { return result; }
};

struct SettingsTable;

extern "C" {
extern MatchSetup *DAT_003e1e84;
extern SettingsTable DAT_003f48e0;
extern int DAT_00396bc8;            /* 1 */
extern int DAT_00396bcc;            /* 100000 */
extern float DAT_00396bd0;          /* 0.0 */
extern float DAT_00396bd4;          /* 1.0 */
extern char DAT_00396b50[];         /* "%5.0f" */
extern char DAT_00396bd8[];         /* "--- CalcWin ---\n" */
extern char DAT_00396bec[];         /* "totalGameNum=%d\n" */
extern char DAT_00396c00[];         /* "GameNum=%d, %d\n" */
extern char DAT_00396c10[];         /* "gameRate=%d\n" */
extern char DAT_00396c20[];         /* "perKansyo" */
extern char DAT_00396c2c[];         /* "perSyori" */
extern char DAT_00396c54[];         /* "Win = %d\n" */
extern char DAT_00396c60[];         /* "--- CalcScore ---\n" */
extern char DAT_00396c74[];         /* "Kansyo" */
extern char DAT_00396c7c[];         /* "Syori" */
extern char DAT_00396c84[];         /* "Game%d: %d, %d : %d, %d" */
extern char DAT_00396c9c[];         /* ", ValPerGame=%d\n" */
extern char DAT_00396cb0[];         /* "TotalValPerGame=%d\n" */
extern char DAT_00396cc4[];         /* "B=%d\n" */
extern char DAT_00396ccc[];         /* "D=%d\n" */
extern char DAT_00396cd4[];         /* "yuragi=%f\n" */
extern char DAT_00396ce0[];         /* "score100" */
extern char DAT_00396cec[];         /* "score80" */
extern char DAT_00396cf4[];         /* "score65" */
extern char DAT_00396cfc[];         /* "score50" */
extern char DAT_00396d14[];         /* "ScoreMy=%d\n" */
extern char DAT_00396d20[];         /* "ScoreRival=%d\n" */
extern char DAT_00396d30[];         /* "success\n" */
extern char DAT_003963d4[];         /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern char DAT_00396428[];         /* "prize.cpp" */
extern char DAT_00396c38[];         /* "m_Result != eMT_RESULT_NUM" */
extern char DAT_00396d04[];         /* "scoreIdx >= 0" */
int FUN_00066a84(SettingsTable *, const char *name, int column);    /* value of a row by its name */
int FUN_000663b8(SettingsTable *, const char *name);                /* number of a row */
int FUN_00066038(SettingsTable *, int row, int column);
int FUN_000143b0(char *, const char *, ...);                        /* sprintf */
int FUN_0000d644(const char *);                                     /* atoi */
void FUN_001469e0(DimGround *self) { DimStep(self); }
static void FUN_001fbc18(...) {}                                    /* debug print, empty here too */
}

#define ASSERT(c, text, line) \
    if (!(c)) { FUN_001fbc18(DAT_003963d4, text, DAT_00396428, line); for (;;) {} }

static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }
static inline float ClampPlace(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (!(v > hi) ? v : hi); }
static inline float ClampScore(const float &v, const float &lo, const int &hi) { return v < lo ? lo : (v > hi ? hi : v); }

extern "C" void FUN_00206590(MatchResult *self)
{
    int my = self->my;
    int rival = self->rival;
    int rate[2] = {0};
    bool fixed = false;
    FUN_001fbc18(DAT_00396bd8);
    if (self->walkover) {
        rate[my] = 0;
        self->games = 0;
        self->result = RESULT_LOST_CLEARLY;
        rate[rival] = 100;
    } else {
        int games[2] = {0};
        int i;
        for (i = 0; i < MAX_GAMES; i++) {
            if (self->win[my][i] != 0) {
                games[my]++;
            } else if (self->win[rival][i] != 0) {
                games[rival]++;
            } else {
                break;
            }
        }
        self->games = i;
        FUN_001fbc18(DAT_00396bec, i);
        FUN_001fbc18(DAT_00396c00, games[0], games[1]);
        int rivalGames = games[rival];
        int myGames = games[my];
        int total = Clamp(myGames + rivalGames, DAT_00396bc8, DAT_00396bcc);
        int *myRate = &rate[my];
        *myRate = games[my] * 100 / total;
        int *rivalRate = &rate[rival];
        *rivalRate = rivalGames * 100 / total;
        FUN_001fbc18(DAT_00396c10, *myRate);
        if (DAT_003e1e84->sets[my] > DAT_003e1e84->sets[rival]) {
            int kind = self->fixed;
            if (kind > 0) {
                switch (kind) {
                case 1:
                    fixed = true;
                    self->result = RESULT_WON_CLEARLY;
                    *myRate = 100;
                    *rivalRate = 0;
                    break;
                case 2:
                    self->result = RESULT_WON;
                    *myRate = 80;
                    fixed = true;
                    *rivalRate = 20;
                    break;
                case 3:
                    self->result = RESULT_WON_BARELY;
                    *myRate = 60;
                    fixed = true;
                    *rivalRate = 40;
                    break;
                }
            } else if (*myRate >= FUN_00066a84(&DAT_003f48e0, DAT_00396c20, 1)) {
                self->result = RESULT_WON_CLEARLY;
            } else if (*myRate >= FUN_00066a84(&DAT_003f48e0, DAT_00396c2c, 1)) {
                self->result = RESULT_WON;
            } else {
                self->result = RESULT_WON_BARELY;
            }
        } else if (DAT_003e1e84->sets[rival] > DAT_003e1e84->sets[my]) {
            if (*rivalRate >= FUN_00066a84(&DAT_003f48e0, DAT_00396c20, 1)) {
                self->result = RESULT_LOST_CLEARLY;
            } else if (*rivalRate >= FUN_00066a84(&DAT_003f48e0, DAT_00396c2c, 1)) {
                self->result = RESULT_LOST;
            } else {
                self->result = RESULT_LOST_BARELY;
            }
        }
    }
    self->results[my] = self->result;
    self->results[rival] = RESULT_WON_CLEARLY - self->result;
    ASSERT(self->result != RESULT_NUM, DAT_00396c38, 7235);
    switch (self->Result()) {
    case RESULT_LOST_CLEARLY:
    case RESULT_LOST:
    case RESULT_LOST_BARELY:
        self->won = false;
        break;
    case RESULT_WON_BARELY:
    case RESULT_WON:
    case RESULT_WON_CLEARLY:
        self->won = true;
        break;
    }
    FUN_001fbc18(DAT_00396c54, self->result);
    self->rate[0] = rate[0];
    self->rate[1] = rate[1];
    FUN_001fbc18(DAT_00396c60);
    float score = 0.0f;
    int winner;
    int loser;
    if (self->won) {
        winner = my;
        loser = rival;
    } else {
        winner = rival;
        loser = my;
    }
    if (self->walkover) {
        self->place = 0.0f;
        score = 100.0f;
    } else if (fixed) {
        switch (self->fixed) {
        case 1:
            score = 100.0f;
            self->place = 1.0f;
            break;
        case 2:
            score = (float)(FUN_00066a84(&DAT_003f48e0, DAT_00396c74, 1) - 1);
            self->place = 1.0f;
            break;
        case 3:
            score = (float)(FUN_00066a84(&DAT_003f48e0, DAT_00396c7c, 1) - 1);
            self->place = 1.0f;
            break;
        }
    } else {
        int count = self->games;
        int sum = 0;
        for (int i = 0; i < self->games; i++) {
            FUN_001fbc18(DAT_00396c84, i, self->win[0][i], self->win[1][i], self->value[0][i], self->value[1][i]);
            if (self->win[winner][i] != 0) {
                FUN_001fbc18(DAT_00396c9c, GAME_VALUE - self->value[loser][i]);
                sum += GAME_VALUE - self->value[loser][i];
            } else {
                FUN_001fbc18(DAT_00396c9c, self->value[winner][i]);
                sum += self->value[winner][i];
            }
        }
        FUN_001fbc18(DAT_00396cb0, sum);
        FUN_001fbc18(DAT_00396cc4, GAME_VALUE);
        FUN_001fbc18(DAT_00396ccc, count);
        int most = count * GAME_VALUE;
        if (most == 0)
            most = 1;
        float place = ClampPlace((float)sum / (float)most, DAT_00396bd0, DAT_00396bd4);
        FUN_001fbc18(DAT_00396cd4, (double)place);
        int share = rate[winner];
        self->place = place;
        int scoreIdx;
        bool limited = false;
        if (share >= 100) {
            scoreIdx = FUN_000663b8(&DAT_003f48e0, DAT_00396ce0);
        } else if (share >= 80) {
            scoreIdx = FUN_000663b8(&DAT_003f48e0, DAT_00396cec);
            limited = true;
        } else if (share >= 65) {
            scoreIdx = FUN_000663b8(&DAT_003f48e0, DAT_00396cf4);
            limited = true;
        } else {
            scoreIdx = FUN_000663b8(&DAT_003f48e0, DAT_00396cfc);
            limited = true;
        }
        ASSERT(scoreIdx >= 0, DAT_00396d04, 7375);
        int lo = FUN_00066038(&DAT_003f48e0, scoreIdx, 1);
        int hi = FUN_00066038(&DAT_003f48e0, scoreIdx + 1, 1);
        float part = (float)(hi - lo);
        part *= place;
        score = (float)lo + part;
        if (limited)
            score = ClampScore(score, (float)lo, hi - 1);
    }
    char text[32];
    FUN_000143b0(text, DAT_00396b50, (double)score);
    int points = FUN_0000d644(text);
    if (points <= FUN_00066a84(&DAT_003f48e0, DAT_00396cfc, 1))
        points = FUN_00066a84(&DAT_003f48e0, DAT_00396cfc, 1) + 1;
    if (self->won) {
        self->score[self->my] = points;
        self->score[self->rival] = FULL_SCORE - self->score[self->my];
    } else {
        self->score[self->rival] = points;
        self->score[self->my] = FULL_SCORE - self->score[self->rival];
    }
    FUN_001fbc18(DAT_00396d14, self->score[self->my]);
    FUN_001fbc18(DAT_00396d20, self->score[self->rival]);
    if (self->score[self->my] == 89)
        FUN_001fbc18(DAT_00396d30);
}
