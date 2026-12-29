/* HSTMATCH module=hstp_trans_main.prx start=0x00125750 end=0x001259ac symbol=FUN_00125750 lang=c++ */
/* Clone of src/eboot/state_transition_0011a57c.cpp (hstclone.py tag c162207): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the four player slots and action fields; exact match verified; names and types await human review. */

#include "hst/action_pair_obj.h"

#include "hst/player_slot.h"

struct GlobB {
    char pad[0x50];
    int cur_player;
};

/* Priority levels: a side only takes over when it outranks the stored level. */
enum { PRIO_LOW = 100, PRIO_MID = 110, PRIO_HIGH = 200, PRIO_HIGHER = 210, PRIO_TOP = 300, PRIO_TOP_ALT = 310 };

extern "C" {
extern PlayerTable *DAT_003e19f0;
extern GlobB *DAT_003e1e84;

extern int FUN_000e24b4(GlobB *, int);
extern int FUN_000e25dc(GlobB *, int);
extern int FUN_000e2708(GlobB *, int);
extern int FUN_000e2c0c(GlobB *, int);

void FUN_00125750(ActionPairObj *self);
}

void FUN_00125750(ActionPairObj *self) {
    self->action[0] = 27;
    self->action[1] = 27;

    int other_side;
    int side_now = self->side;
    int claimed = self->claimed_side;
    other_side = !side_now;

    if (claimed != side_now) {
        if (FUN_000e2c0c(DAT_003e1e84, side_now) && self->priority < PRIO_TOP_ALT) {
            self->claimed_side = side_now;
            self->priority = PRIO_TOP_ALT;
            self->action[0] = 11;
            self->action[1] = 23;
            return;
        }
        if (FUN_000e2708(DAT_003e1e84, side_now) && self->priority < PRIO_HIGHER) {
            self->claimed_side = side_now;
            self->priority = PRIO_HIGHER;
            self->action[0] = 17;
            self->action[1] = 22;
            return;
        }
        if ((FUN_000e24b4(DAT_003e1e84, side_now) || FUN_000e25dc(DAT_003e1e84, side_now)) && self->priority < PRIO_MID) {
            self->claimed_side = side_now;
            self->priority = PRIO_MID;
            self->action[0] = 5;
            int index = DAT_003e1e84->cur_player;
            PlayerTable *game = DAT_003e19f0;
            PlayerObj *cur = game->players[index];
            self->action[1] = (self->side == cur->unk144) ? 21 : 24;
            return;
        }
    }

    if (self->claimed_side != other_side) {
        if (FUN_000e2c0c(DAT_003e1e84, other_side) && self->priority < PRIO_TOP) {
            self->claimed_side = other_side;
            self->priority = PRIO_TOP;
            self->action[0] = 11;
            self->action[1] = 25;
            return;
        }
        if (FUN_000e2708(DAT_003e1e84, other_side) && self->priority < PRIO_HIGH) {
            self->claimed_side = other_side;
            self->priority = PRIO_HIGH;
            self->action[0] = 17;
            return;
        }
        if ((FUN_000e24b4(DAT_003e1e84, other_side) || FUN_000e25dc(DAT_003e1e84, other_side)) && self->priority < PRIO_LOW) {
            self->claimed_side = other_side;
            self->priority = PRIO_LOW;
            self->action[0] = 5;
            return;
        }
    }
}
