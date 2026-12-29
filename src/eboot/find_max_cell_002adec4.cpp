/* HSTMATCH module=EBOOT.BIN start=0x002adec4 end=0x002adfc4 symbol=FUN_002adec4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the grid of the shared history header in place of a plain array; the comment names the costume in use; the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
#include "hst/online_history.h"
#include "hst/player_setup.h"

extern "C" {
extern SlotInfo *FUN_0008882c(Game *game);
extern Game *DAT_003386b0;
extern Save *DAT_003415a8;
extern PlayerSetup DAT_003417b8[];
int FUN_002adec4(int *outRow, int *outCol);
}

/* Finds the character and costume used most, counting the pair in use once more than recorded; returns how often. */
int FUN_002adec4(int *outRow, int *outCol)
{
    SlotInfo *player = FUN_0008882c(DAT_003386b0);
    PlayerSetup *setup = &DAT_003417b8[player->index];
    short chara = setup->chara;
    short costume = setup->unk22;
    History *history = &DAT_003415a8->history;
    int bestRow = 0;
    int bestCol = 0;
    u16 best = 0;

    for (int i = 0; i < GRID_ROWS; i++) {
        for (int j = 0; j < GRID_COLS; j++) {
            u16 used = history->grid[i][j];
            if (i == chara && j == costume) {
                used = used < 0xffff ? used + 1 : used;
            }
            if (best < used) {
                best = used;
                bestRow = i;
                bestCol = j;
            }
        }
    }
    *outRow = bestRow;
    *outCol = bestCol;
    return best;
}
