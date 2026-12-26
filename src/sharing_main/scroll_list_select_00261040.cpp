/* HSTMATCH module=hstp_trans_main.prx start=0x00261040 end=0x0026129c symbol=FUN_00261040 lang=c++ */
/* Clone of src/eboot/scroll_list_select_00250cec.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003a490d;
extern unsigned char DAT_003a490e;
extern int DAT_003a56bc;
extern int DAT_003a56c0;
extern Arena *DAT_003ea8e8;
extern int DAT_003f3ab0;
extern int DAT_003f3ab4;
int FUN_002bd2a8(int score);
}
inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }
inline void Rank(float score)
{
    if (score >= 0.0f)
        FUN_002bd2a8((int)score);
}
inline bool IsSecondList(ScrollListObj *self)
{
    bool second = true;
    if (self->kind != 4 && self->kind != 6)
        second = false;
    return second;
}

extern "C" void FUN_00261040(ScrollListObj *self, int index)
{
    if (IsSecondList(self)) {
        self->unk300 = index;
        if (index == 0) {
            DAT_003f3ab4 = 0;
            DAT_003a490e = 1;
        } else {
            DAT_003f3ab4 = self->items[index]->id;
            DAT_003a490e = 0;
        }
    } else {
        self->unk2fc = index;
        if (index == 0) {
            DAT_003f3ab0 = 0;
            DAT_003a490d = 1;
        } else {
            DAT_003f3ab0 = self->items[index]->id;
            DAT_003a490d = 0;
        }
        for (int i = 0; i < 5; i++) {
            for (int side = 0; side < 2; side++) {
                ScoreTable *table = &DAT_003ea8e8->scores;
                Rank(table->score[side != 0][index][i]);
                table = &DAT_003ea8e8->scores;
                Rank(table->score[1][index][Max(DAT_003a56bc, i - 1)]);
                table = &DAT_003ea8e8->scores;
                Rank(table->score[0][index][Max(DAT_003a56c0, i - 1)]);
            }
        }
    }
}
