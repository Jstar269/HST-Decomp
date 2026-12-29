/* HSTMATCH module=hstp_trans_main.prx start=0x0012da5c end=0x0012dc54 symbol=__ct__10DemoCameraFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (near miss wip/state_ctor_00122888.c, completed: third argument of FUN_0012fdcc is the state pointer); corrected by an AI agent (Claude Code, claude-opus-5-6): written in C++ as a real constructor with plain arrays; exact match verified; names and types await human review. */
#include "hst/actor_state.h"
#pragma exceptions off

/* The game's common base object. */
struct DrawNode {
    DrawNode();
    virtual ~DrawNode();
    char pad04[0x3c - 4];
};

/* One of the three objects that show a camera; it knows the slot with its row of the state table. */
struct DemoCameraShot : ActorChild {
    DemoCameraShot();
};

struct DemoCameraFade {
    char pad00[0x50];
    DemoCameraFade();
};

/* The demo camera as a class; C sources see it as ActorState (hst/actor_state.h). */
struct DemoCamera : DrawNode {
    DemoCamera();
    virtual ~DemoCamera();

    DemoCameraShot *children[ACTOR_CHILD_COUNT];    /* 0x3c */
    StateRow *slots[ACTOR_CHILD_COUNT];             /* 0x48 row of the current state first */
    DemoCameraFade *unk54;
    int stateIdx;                                   /* 0x58 */
    int unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    int unk74;
    bool active;                                    /* 0x78 */
    bool unk79;
    bool unk7a;
    bool unk7b;
    bool unk7c;
    int unk80;
    float unk84;
    float unk88;
    bool unk8c;
    int unk90;
    bool unk94;
    bool unk95;
    int unk98;
    int unk9c;
};

extern "C" {
extern StateRow DAT_003e48c4[];     /* the state table */
void FUN_0012fdcc(DemoCamera *, int slot, StateRow *);
void FUN_0013d6dc(int, int *);
int FUN_001304d0(DemoCamera *, int);
void FUN_0012fd6c(float, DemoCamera *, StateRow *, StateRow *);
}

/* Creates the three shots and the helper object, clears the state and enters the first row of the state table. */
DemoCamera::DemoCamera() : unk54(0)
{
    for (int i = 0; i < ACTOR_CHILD_COUNT; i++) {
        children[i] = 0;
        children[i] = new DemoCameraShot;
        slots[i] = 0;
        children[i]->slot = &slots[i];
        children[i]->index = i;
    }
    unk54 = new DemoCameraFade;
    active = false;
    unk79 = false;
    unk7a = true;
    unk7b = false;
    unk7c = false;
    unk80 = -1;
    unk84 = -1.0f;
    unk88 = 0.0f;
    unk8c = false;
    unk90 = 0;
    unk94 = false;
    unk95 = false;
    unk98 = 0;
    unk9c = 0;
    stateIdx = 0;
    unk5c = 0;
    unk60 = 0.0f;
    unk64 = 0.0f;
    unk68 = 0.0f;
    unk6c = -1.0f;
    unk70 = 0.0f;
    unk74 = 0;
    if (DAT_003e48c4[stateIdx].unk4e == 0) {
        StateRow *row = &DAT_003e48c4[stateIdx];
        slots[0] = row;
        FUN_0012fdcc(this, 0, row);
    } else {
        int found;
        int time = (int)DAT_003e48c4[stateIdx].unk1c;
        FUN_0013d6dc(DAT_003e48c4[stateIdx].unk46, &found);
        int next = FUN_001304d0(this, found);
        FUN_0012fd6c((float)time, this, &DAT_003e48c4[stateIdx], &DAT_003e48c4[next]);
    }
}
