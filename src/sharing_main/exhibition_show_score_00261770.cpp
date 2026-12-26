/* HSTMATCH module=hstp_trans_main.prx start=0x00261770 end=0x00261958 symbol=FUN_00261770 lang=c++ data=0x003a56c4 */
/* Reconstruction by an AI agent: port of exhibition_show_score_0025141c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the two readers of the score table add up the address in their parameters (`score[!single][who]` puts the address of the table last), and they take the table at different places. */
#include "hst/exhibition_menu.h"

/* Results of one character: [3] is the best score, [4] is negative while the fourth level is closed. */
struct Record {
    signed char result[6];
};

enum { RESULT_SCORE = 3, RESULT_OPEN = 4 };

struct ScoreTable {
    Record record[2][16];       /* one picture for both players or not; character */

    static signed char Read(bool single, int table, int who, int i)
    {
        unsigned group = !single * sizeof(Record[16]);
        table = group + table;
        who *= sizeof(Record);
        who += table;
        return ((const Record *)who)->result[i];
    }
    static signed char ReadLast(bool single, int who, int table, int i)
    {
        unsigned group = !single * sizeof(Record[16]);
        table = group + table;
        who *= sizeof(Record);
        who += table;
        return ((const Record *)who)->result[i];
    }
    signed char Get(bool single, int who, int i) const { return Read(single, (int)this, who, i); }
    bool IsOpen(bool single, int who) const { return ReadLast(single, who, (int)this, RESULT_OPEN) >= 0; }
};

struct SaveData {
    char pad00000[0x86c10];
    ScoreTable scores;          /* 0x86c10 */
};

extern "C" {
extern int DAT_003a4908;                /* level */
extern bool DAT_003a490c;               /* one picture stands for both players */
extern bool DAT_003a490d;               /* the character is drawn by lot */
extern int DAT_003f3ab0;                /* picture of the character */
extern SaveData *DAT_003ea8e8;
unsigned char FUN_001d5580(void);
void FUN_002612bc(ExhibitionMenu *, int score, bool single);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline void SetLevel(ExhibitionMenu *self, int level)
{
    self->level = level;
    DAT_003a4908 = level;
}

/* Shows the best score of the chosen character; without the fourth level it only keeps the level in range. */
extern "C" void FUN_00261770(ExhibitionMenu *self)
{
    self->unk30c = FUN_001d5580();
    if (self->unk30c == 0) {
        bool single = DAT_003a490c;
        SetLevel(self, Clamp(self->level, 0, 2));
        if (DAT_003ea8e8->scores.IsOpen(single, DAT_003f3ab0))
            return;
    } else {
        int score = Clamp(DAT_003ea8e8->scores.Get(DAT_003a490c, DAT_003f3ab0, RESULT_SCORE), -1, 100);
        if (score >= 0 && !DAT_003a490d)
            FUN_002612bc(self, score, !DAT_003a490d && DAT_003a490c);
        else
            FUN_002612bc(self, -1, !DAT_003a490d && DAT_003a490c);
    }
}
