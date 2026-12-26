/* HSTMATCH module=hstp_trans_main.prx start=0x0017cc80 end=0x0017cdfc symbol=FUN_0017cc80 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) of the debug version of src/eboot/step_choice_index_00170a08.cpp; MATCH-PENDING matching idiom: current is a long only so that it gets its own register beside index; exact match verified; names and types await human review. */

struct Player;

/* What the player table returns for a player. */
struct PlayerInfo {
    int unk00;
    float unk04;             /* 0x04 */
};

struct PlayerTable {
    char pad00[0x3e8];
    PlayerInfo *(*infoOf)(Player *player);  /* 0x3e8 */
};

/* The object whose choices are stepped through; it can tell which player it belongs to. */
struct Selector {
    char pad00[0x558];
    Player *(*player)(Selector *self);      /* 0x558 */
};

extern "C" {
extern PlayerTable *DAT_003ea858;
extern int DAT_003f3aac;
int FUN_0025df78(int, float);
int FUN_0025e0c0(int, int, int);
}

extern "C" {
void FUN_00177f38(const char *, ...);
extern const char DAT_00387a88[], DAT_00387ac4[]; /* the message and the file of an assertion */
extern const char DAT_00387c14[], DAT_00387c20[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_00177f38(DAT_00387a88, text, DAT_00387ac4, line); for (;;) {} }

/* Moves `index` by `step` through the choices the player's state allows (two to four of them, out of a ring of four).
   Stepping past either end of the ring wraps only when `wrap` is set; when no allowed choice is found the index stays. */
extern "C" int FUN_0017cc80(Selector *self, int index, int step, int wrap)
{
    int limit;
    long current = index;    /* a long keeps it apart from `index`, as retail does */
    int i = 0;
    int id;

    ASSERT(step != 0, DAT_00387c14, 3531);
    id = FUN_0025df78(DAT_003f3aac, DAT_003ea858->infoOf(self->player(self))->unk04);
    if (FUN_0025e0c0(DAT_003f3aac, 15, id) != 0) {
        limit = 4;
    } else if (FUN_0025e0c0(DAT_003f3aac, 4, id) != 0) {
        limit = 3;
    } else {
        limit = 2;
    }
    for (;;) {
        current += step;
        if (current < 0) {
            if (wrap != 0) {
                current = 3;
            } else {
                current = index;
                break;
            }
        } else if (current >= 4) {
            if (wrap != 0) {
                current = 0;
            } else {
                current = index;
                break;
            }
        }
        if (current < limit) {
            break;
        }
        i++;
        ASSERT(i <= 10000, DAT_00387c20, 3572);
    }
    return current;
}
