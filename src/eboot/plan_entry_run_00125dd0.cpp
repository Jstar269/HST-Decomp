/* HSTMATCH module=EBOOT.BIN start=0x00125dd0 end=0x0012603c symbol=FUN_00125dd0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane terraflex); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Runs the action of the current plan entry when the player's level is high enough for it (or the entry is always
   allowed), then goes on to the next entry when asked to. */
enum { MODE_FREE = 2, LEVEL_STAT = 5 };
enum { SHOT_ANY = 15 };     /* shot kind that needs no level */

struct PlanEntry {
    char pad00[0x4a];
    char first;             /* 0x4a shot kind */
    char second;            /* 0x4b shot kind */
    char special;           /* 0x4c */
};
struct RallyPlayer {
    char pad00[0x58];
    int type;               /* 0x58 */
};
struct RallyState {
    char pad00[0x80];
    RallyPlayer *child;      /* 0x80 */
    char pad84[0x8c - 0x84];
    int mode;               /* 0x8c */
    int GetMode() const { return mode; }
};
struct Match {
    char pad00[0x58];
    int level;              /* 0x58 */
};
struct Game {
    char pad00[0x9c];
    Match *match;           /* 0x9c */
};
struct Plan {
    char pad00[0x90];
    PlanEntry **entry;      /* 0x90 */
    int target;             /* 0x94 */
};
extern "C" {
extern RallyState *DAT_00340284;
extern Game *DAT_003386b0;
int FUN_00131a78(RallyState *state, int stat);
void FUN_00124bf8(RallyPlayer *child, int target, PlanEntry *entry);
void FUN_0012603c(Plan *plan, PlanEntry *entry);
}
inline void Start(Plan *plan, RallyPlayer *child, PlanEntry *entry, int first, int second, bool always)
{
    if (first == 1 || second == 1 || first == 2 || second == 2 || first == SHOT_ANY || second == SHOT_ANY) {
        int level = DAT_003386b0->match->level;
        if (FUN_00131a78(DAT_00340284, LEVEL_STAT) < level) {
            if (!always)
                return;
        }
        FUN_00124bf8(child, plan->target, *plan->entry);
    } else if (first == 5 || second == 5 || first == 6 || second == 6 || first == 7 || second == 7 || first == 8 ||
               second == 8 || first == 9 || second == 9 || entry->special != 0) {
        if (DAT_00340284->mode != MODE_FREE) {
            if (!always) {
                int level = DAT_003386b0->match->level;
                if (level > FUN_00131a78(DAT_00340284, LEVEL_STAT))
                    return;
            }
        }
        FUN_00124bf8(child, plan->target, *plan->entry);
    }
}

extern "C" void FUN_00125dd0(Plan *plan, int next)
{
    PlanEntry *entry = *plan->entry;
    RallyPlayer *child = DAT_00340284->child;
    bool free = child->type == 4 || child->type == 7;
    if (entry == 0)
        return;
    int first = entry->first;
    bool any = free | (first == SHOT_ANY);
    int mode = DAT_00340284->GetMode();
    int second = entry->second;
    bool always = any | (second == SHOT_ANY);
    if (mode != MODE_FREE && !always) {
        int level = DAT_003386b0->match->level;
        if (level > FUN_00131a78(DAT_00340284, LEVEL_STAT))
            return;
    }
    Start(plan, child, entry, first, second, always);
    if (next != 0)
        FUN_0012603c(plan, entry);
}
