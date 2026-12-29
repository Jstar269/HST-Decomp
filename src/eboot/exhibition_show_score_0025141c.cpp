/* HSTMATCH module=EBOOT.BIN start=0x0025141c end=0x00251604 symbol=FUN_0025141c lang=c++ data=0x002fcbd0 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the table is picked with `single ? 0 : 1`; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a local reference to the scores that is used once. */
#include "hst/exhibition_menu.h"

/* Results of one character: [3] is the best score, [4] is negative while the fourth level is closed. */
struct Record {
    signed char result[6];
};

enum { RESULT_SCORE = 3, RESULT_OPEN = 4 };

struct ScoreTable {
    Record record[2][16];       /* one picture for both players or not; character */

    signed char Get(bool single, int who, int i) const { return record[single ? 0 : 1][who].result[i]; }
    bool IsOpen(bool single, int who) const { return Get(single, who, RESULT_OPEN) >= 0; }
};

struct SaveData {
    char pad00000[0x86c10];
    ScoreTable scores;          /* 0x86c10 */
};

extern "C" {
extern int DAT_002fbef4;                /* level */
extern bool DAT_002fbef8;               /* one picture stands for both players */
extern bool DAT_002fbef9;               /* the character is drawn by lot */
extern int DAT_0034a780;                /* picture of the character */
extern SaveData *DAT_003415a8;
unsigned char FUN_001c7158(void);
void FUN_00250f68(ExhibitionMenu *, int score, bool single);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline void SetLevel(ExhibitionMenu *self, int level)
{
    self->level = level;
    DAT_002fbef4 = level;
}

/* Shows the best score of the chosen character; without the fourth level it only keeps the level in range. */
extern "C" void FUN_0025141c(ExhibitionMenu *self)
{
    self->unk30c = FUN_001c7158();
    if (self->unk30c == 0) {
        bool single = DAT_002fbef8;
        SetLevel(self, Clamp(self->level, 0, 2));
        const ScoreTable &scores = DAT_003415a8->scores;
        if (scores.IsOpen(single, DAT_0034a780))
            return;
    } else {
        int score = Clamp(DAT_003415a8->scores.Get(DAT_002fbef8, DAT_0034a780, RESULT_SCORE), -1, 100);
        if (score >= 0 && !DAT_002fbef9)
            FUN_00250f68(self, score, !DAT_002fbef9 && DAT_002fbef8);
        else
            FUN_00250f68(self, -1, !DAT_002fbef9 && DAT_002fbef8);
    }
}
