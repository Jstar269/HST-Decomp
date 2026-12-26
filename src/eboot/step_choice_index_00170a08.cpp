/* HSTMATCH module=EBOOT.BIN start=0x00170a08 end=0x00170b30 symbol=FUN_00170a08 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/step_index_00170a08.c, rewritten against the disassembly; MATCH-PENDING matching idiom: current is a long only so that it gets its own register beside index; exact match verified; names and types await human review. */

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
extern PlayerTable *DAT_00341518;
extern int DAT_0034a77c;
int FUN_0024dd40(int, float);
int FUN_0024de88(int, int, int);
}

/* Moves `index` by `step` through the choices the player's state allows (two to four of them, out of a ring of four).
   Stepping past either end of the ring wraps only when `wrap` is set; when no allowed choice is found the index stays. */
extern "C" int FUN_00170a08(Selector *self, int index, int step, int wrap)
{
    int limit;
    long current = index;    /* a long keeps it apart from `index`, as retail does */
    int i = 0;
    int id;

    id = FUN_0024dd40(DAT_0034a77c, DAT_00341518->infoOf(self->player(self))->unk04);
    if (FUN_0024de88(DAT_0034a77c, 15, id) != 0) {
        limit = 4;
    } else if (FUN_0024de88(DAT_0034a77c, 4, id) != 0) {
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
        if (++i > 10000) {
            current = index;
            break;
        }
    }
    return current;
}
