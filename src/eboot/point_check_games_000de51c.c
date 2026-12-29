/* HSTMATCH module=EBOOT.BIN start=0x000de51c end=0x000dea20 symbol=FUN_000de51c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the two point checks are inline functions of the file, so no pragma is needed, and the win test is one function; exact match verified; names and types await human review. */
/* Would the next point win a set? The side that has game point must also need only this game for the set. The two
   point checks are in the game out of line as well (0x000de2c8 and 0x000de3f0, with sources of their own). */
#include "hst/rule_obj.h"

typedef struct Player {
    char pad000[0x144];
    int side;               /* 0x144 */
} Player;

typedef struct Game {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
} Game;

enum { ANY_SIDE = -1, NO_SIDE = -1 };

extern Game *DAT_003386b0;
extern u8 DAT_003417bb;      /* 1: a game needs no lead of two points */
extern u8 DAT_00338b48;
int FUN_000def0c(RuleObj *);  /* is this game a tie-break? */
int FUN_000de51c(RuleObj *, int);

static inline u8 WinsNextPoint(RuleObj *rule, int side)
{
    if (FUN_000def0c(rule))
        return rule->points[side] + 1 > 8 || (rule->points[side] + 1 >= 7 && rule->points[side] + 1 - rule->points[side ^ 1] >= 2);
    return rule->points[side] + 1 >= rule->pointsPerGame && (rule->points[side] + 1 - rule->points[side ^ 1] >= 2 || DAT_003417bb == 1);
}

static inline u8 ServerHasGamePoint(RuleObj *rule, int side)
{
    int server = DAT_003386b0->players[rule->base]->side;
    if (side < 0 || side == server)
        return WinsNextPoint(rule, server);
    return 0;
}

static inline u8 ReceiverHasGamePoint(RuleObj *rule, int side)
{
    int receiver = DAT_003386b0->players[rule->base]->side ^ 1;
    if (side < 0 || side == receiver)
        return WinsNextPoint(rule, receiver);
    return 0;
}

int FUN_000de51c(RuleObj *rule, int side)
{
    int winner;
    if (DAT_00338b48)
        return 0;
    winner = DAT_003386b0->players[rule->base]->side;
    if (ServerHasGamePoint(rule, ANY_SIDE) && ReceiverHasGamePoint(rule, ANY_SIDE)) {
        if (side == ANY_SIDE)
            return FUN_000de51c(rule, 0) || FUN_000de51c(rule, 1);
        winner = side;
    } else if (!ServerHasGamePoint(rule, ANY_SIDE)) {
        if (ReceiverHasGamePoint(rule, ANY_SIDE))
            winner ^= 1;
        else
            winner = NO_SIDE;
    }
    if (winner >= 0 && (side < 0 || side == winner)) {
        int need = rule->gamesPerSet;
        int games = rule->games[winner] + 1;
        if (games >= need + 1)
            return 1;
        if (games >= need && games - rule->games[winner ^ 1] >= 2)
            return 1;
    }
    return 0;
}
