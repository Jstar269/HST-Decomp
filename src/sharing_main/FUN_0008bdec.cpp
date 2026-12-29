/* HSTMATCH module=hstp_trans_main.prx start=0x0008bdec end=0x0008c1d0 symbol=FUN_0008bdec lang=c++ */
/* Clone of src/eboot/FUN_0008a72c.cpp (hstclone.py tag twin11100306-hstp_trans_main.prx): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed scene, player, session and state object; the current player comes from an inline function used twice. MATCH-PENDING matching idiom: the second test in `forced` can't change its value, but the game has it; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003e19f8;
extern MemberSession *DAT_003e1e04;
extern MatchSides *DAT_003e1e84;
extern void *DAT_003e1f60;

int FUN_00123394(Obj *);
ModeInfo *FUN_0023ce60(void);
int FUN_000e3144(void *);
int FUN_000e23f4(void *, int);
int FUN_000e2424(void *, int);
int FUN_000e2454(void *, int);
int FUN_000e2484(void *, int);
unsigned char FUN_002c7788(void);
int FUN_00100ef4(void *);
void FUN_0012e644(void *, int);
}

/* The player of the own member in a session, else the first player. */
static inline Obj *CurrentPlayer(Scene *scene)
{
    Obj *player = 0;
    if (DAT_003e19f8 != 0) {
        MemberSession *session = DAT_003e1e04;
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
    if (DAT_003e19f8 != 0 && FUN_00100ef4(DAT_003e1f60) != 0) {
        return 0;
    }
    if (scene->unk4c == 0) {
        switch (scene->state) {
        case 5:
        case 7:
            allowed = (FUN_00123394(scene->unk9c) >= 0);
            break;
        case 6:
            allowed = (FUN_00123394(scene->unk9c) >= 0) &&
                      !FUN_000e3144(DAT_003e1e84);
            break;
        }
    }
    return allowed;
}

/* Starts state 7 of the scene when it was asked for, or when the player on turn asks for it with the button; returns whether it did. */
extern "C" int FUN_0008bdec(Scene *scene, int checkPlayer)
{
    unsigned char requested;
    int trigger;
    bool activeSide;
    bool samePlayer;
    int side;
    int playerNumber;
    int ballNumber;
    ModeInfo *info;

    if (DAT_003e19f8 != 0) {
        if (scene->timer <= 0) {
            return 0;
        }
    }
    if (FUN_00123394(scene->unk9c) >= 0) {
        requested = scene->unk59;
        bool again = requested != 0 && scene->state == 7;
        bool forced = requested != 0 || again;

        trigger = 0;
        info = FUN_0023ce60();
        if (info->mode == 0) {
            checkPlayer = 0;
        }

        if (!forced && checkPlayer != 0) {
            side = CurrentPlayer(scene)->side;
            ballNumber = scene->ball->unk234;
            playerNumber = CurrentPlayer(scene)->number;

            samePlayer = (ballNumber == playerNumber);

            activeSide = (FUN_000e3144(DAT_003e1e84) != 0 ||
                     DAT_003e1e84->unka4 == side ||
                     DAT_003e1e84->unka0 == side);

            info = FUN_0023ce60();
            if (info->mode == 2) {
                activeSide = activeSide | (DAT_003e1e84->unk9c == side);
            }

            if (activeSide && (FUN_000e3144(DAT_003e1e84) != 0 ||
                          (samePlayer && (FUN_000e23f4(DAT_003e1e84, -1) != 0 ||
                                       FUN_000e2424(DAT_003e1e84, -1) != 0 ||
                                       FUN_000e2454(DAT_003e1e84, -1) != 0 ||
                                       FUN_000e2484(DAT_003e1e84, -1) != 0)))) {
                trigger = 1;
            }

            if ((FUN_002c7788() & 0x10) != 0) {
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
                FUN_0012e644(scene->unk8c->state, 1);
                return 1;
            }
        }

        FUN_0012e644(scene->unk8c->state, 0);
    }
    return 0;
}
