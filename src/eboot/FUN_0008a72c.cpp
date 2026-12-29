/* HSTMATCH module=EBOOT.BIN start=0x0008a72c end=0x0008ab10 symbol=FUN_0008a72c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (from the near miss wip/FUN_0008a72c_near.cpp); the mode check is an inline helper returning unsigned char whose early `return 0` rejoins the caller's test with a folded zero; corrected by an AI agent (Claude Code, claude-opus-5-6): typed scene, player, session and state object; the current player comes from an inline function used twice. MATCH-PENDING matching idiom: the second test in `forced` can't change its value, but the game has it; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/ball.h"
#include "hst/member_session.h"
#include "hst/state_obj.h"

struct Obj {
    char pad00[0x80];
    StateObj *state;
    char pad84[0x144 - 0x84];
    int side;
    int number;
};
struct MatchSides {
    char pad00[0x9c];
    int unk9c, unka0, unka4;
};
struct ModeInfo {
    char pad00[4];
    int mode;
};

extern "C" {
extern unsigned char DAT_003386b8;
extern MemberSession *DAT_00338ac4;
extern MatchSides *DAT_00338b44;
extern void *DAT_00338c20;

int FUN_001181c0(Obj *);
ModeInfo *FUN_0022cd60(void);
int FUN_000def58(void *);
int FUN_000de208(void *, int);
int FUN_000de238(void *, int);
int FUN_000de268(void *, int);
int FUN_000de298(void *, int);
unsigned char FUN_002b79e8(void);
int FUN_000fb7b8(void *);
void FUN_00123470(void *, int);
}

/* The player of the own member in a session, else the first player. */
static inline Obj *CurrentPlayer(Scene *scene)
{
    Obj *player = 0;
    if (DAT_003386b8 != 0) {
        MemberSession *session = DAT_00338ac4;
        int index = session->found;
        if (GetMember(session, index)->used)
            player = scene->players[index];
    }
    if (player == 0) {
        player = scene->players[0];
    }
    return player;
}

/* Whether the scene may change its mode now. */
static inline unsigned char CheckMode(Scene *scene)
{
    unsigned char allowed = 0;
    if (DAT_003386b8 != 0 && FUN_000fb7b8(DAT_00338c20) != 0) {
        return 0;
    }
    if (scene->unk4c == 0) {
        switch (scene->state) {
        case 5:
        case 7:
            allowed = (FUN_001181c0(scene->unk9c) >= 0);
            break;
        case 6:
            allowed = (FUN_001181c0(scene->unk9c) >= 0) &&
                      !FUN_000def58(DAT_00338b44);
            break;
        }
    }
    return allowed;
}

/* Starts state 7 of the scene when it was asked for, or when the player on turn asks for it with the button; returns whether it did. */
extern "C" int FUN_0008a72c(Scene *scene, int checkPlayer)
{
    unsigned char requested;
    int trigger;
    bool activeSide;
    bool samePlayer;
    int side;
    int playerNumber;
    int ballNumber;
    ModeInfo *info;

    if (DAT_003386b8 != 0) {
        if (scene->timer <= 0) {
            return 0;
        }
    }
    if (FUN_001181c0(scene->unk9c) >= 0) {
        requested = scene->unk59;
        bool again = requested != 0 && scene->state == 7;
        bool forced = requested != 0 || again;

        trigger = 0;
        info = FUN_0022cd60();
        if (info->mode == 0) {
            checkPlayer = 0;
        }

        if (!forced && checkPlayer != 0) {
            side = CurrentPlayer(scene)->side;
            ballNumber = scene->ball->unk234;
            playerNumber = CurrentPlayer(scene)->number;

            samePlayer = (ballNumber == playerNumber);

            activeSide = (FUN_000def58(DAT_00338b44) != 0 ||
                     DAT_00338b44->unka4 == side ||
                     DAT_00338b44->unka0 == side);

            info = FUN_0022cd60();
            if (info->mode == 2) {
                activeSide = activeSide | (DAT_00338b44->unk9c == side);
            }

            if (activeSide && (FUN_000def58(DAT_00338b44) != 0 ||
                          (samePlayer && (FUN_000de208(DAT_00338b44, -1) != 0 ||
                                       FUN_000de238(DAT_00338b44, -1) != 0 ||
                                       FUN_000de268(DAT_00338b44, -1) != 0 ||
                                       FUN_000de298(DAT_00338b44, -1) != 0)))) {
                trigger = 1;
            }

            if ((FUN_002b79e8() & 0x10) != 0) {
                trigger = 1;
            }
        }

        if (forced || trigger) {
            if (CheckMode(scene)) {
                scene->next = 7;
                scene->busy = trigger;
                StateObj *state = scene->unk8c->state;
                state->unk7a = requested != 0 || trigger != 0;
                scene->unk8c->state->unk7b = trigger;
                FUN_00123470(scene->unk8c->state, 1);
                return 1;
            }
        }

        FUN_00123470(scene->unk8c->state, 0);
    }
    return 0;
}
