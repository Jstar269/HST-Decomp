/* HSTMATCH module=EBOOT.BIN start=0x00250cec end=0x00250f48 symbol=FUN_00250cec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* Selects a list entry: stores its id in the global of the list's kind and, for the character lists, ranks
   the scores of the entry. The arena view only names the field that is read here. */
#include "hst/scroll_list_obj.h"

struct ScoreTable {
    signed char score[2][16][6];
};
struct Arena {
    char pad[0x86c10];
    ScoreTable scores; /* 0x86c10 */
};
extern "C" {
extern unsigned char DAT_002fbef9;
extern unsigned char DAT_002fbefa;
extern int DAT_002fcbc8;
extern int DAT_002fcbcc;
extern Arena *DAT_003415a8;
extern int DAT_0034a780;
extern int DAT_0034a784;
int FUN_002ada80(int score);
}
inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }
inline void Rank(float score)
{
    if (score >= 0.0f)
        FUN_002ada80((int)score);
}
inline bool IsSecondList(ScrollListObj *self)
{
    bool second = true;
    if (self->kind != 4 && self->kind != 6)
        second = false;
    return second;
}

extern "C" void FUN_00250cec(ScrollListObj *self, int index)
{
    if (IsSecondList(self)) {
        self->unk300 = index;
        if (index == 0) {
            DAT_0034a784 = 0;
            DAT_002fbefa = 1;
        } else {
            DAT_0034a784 = self->items[index]->id;
            DAT_002fbefa = 0;
        }
    } else {
        self->unk2fc = index;
        if (index == 0) {
            DAT_0034a780 = 0;
            DAT_002fbef9 = 1;
        } else {
            DAT_0034a780 = self->items[index]->id;
            DAT_002fbef9 = 0;
        }
        for (int i = 0; i < 5; i++) {
            for (int side = 0; side < 2; side++) {
                ScoreTable *table = &DAT_003415a8->scores;
                Rank(table->score[side != 0][index][i]);
                table = &DAT_003415a8->scores;
                Rank(table->score[1][index][Max(DAT_002fcbc8, i - 1)]);
                table = &DAT_003415a8->scores;
                Rank(table->score[0][index][Max(DAT_002fcbcc, i - 1)]);
            }
        }
    }
}
