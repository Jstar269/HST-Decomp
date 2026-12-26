/* HSTMATCH module=hstp_trans_main.prx start=0x0012e9b4 end=0x0012ee68 symbol=FUN_0012e9b4 lang=c++ */
/* Reconstruction by an AI agent: port of camera_replay_start_001237e0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Starts the next demo camera: takes the state that was set beforehand, or searches the state table for the next
   usable row of the wanted kind, and switches the actor to it. */
#include "hst/actor_state.h"
#include "hst/scan_slot.h"

#define SCAN_SLOT_COUNT 225
#define SLOT_TYPE_A 3
#define SLOT_TYPE_B 2

struct CamEnv {
    char pad00[0xf2];
    unsigned char unkf2;    /* 0xf2 */
    char padf3[0x128 - 0xf3];
    int turn;               /* 0x128 */
    int pick;               /* 0x12c */
};

struct CamScene {
    char pad00[0x58];
    int time;               /* 0x58 */
};

struct CamGame {
    char pad00[0x9c];
    CamScene *scene;        /* 0x9c */
};

extern CamEnv *DAT_003e95c4;
extern void *DAT_003e1e84;
extern CamGame *DAT_003e19f0;
extern unsigned DAT_003ba2c8;       /* seed of the global generator */
extern const int DAT_00381190;          /* chance in percent */
extern const int DAT_00381194;
extern int DAT_003e47d4;            /* slot of the last camera of the first kind */
extern int DAT_003e47d8;
extern int DAT_003e47dc;            /* no camera of the second kind was found */
extern int DAT_003e47e0;            /* no camera of the first kind was found */
extern int DAT_00381180;            /* slot of the last camera of the second kind */
extern int DAT_00381184;
extern int DAT_00381188;            /* state to switch to */
extern ScanSlot DAT_003e48c4[SCAN_SLOT_COUNT];

extern "C" {
void FUN_0022520c(int);
int FUN_00130404(ActorState *);
int FUN_000e23f4(void *, int);
void FUN_00130af0(ActorState *, int);
void FUN_0001ef14(ActorState *, int);
int FUN_001304d0(ActorState *, int);
}

static inline int NextRandom()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

extern "C" void FUN_0012e9b4(ActorState *self)
{
    int advance;
    int chance = DAT_00381190;
    advance = self->unk7a;
    if (DAT_003e95c4->unkf2)
        chance = DAT_00381194;
    self->unk90 = DAT_003e19f0->scene->time;
    self->unk60 = 0.0f;
    self->unk64 = 0.0f;
    FUN_0022520c(self->unk54);
    self->unk94 = (self->unk95 || NextRandom() % 100 < chance) && FUN_00130404(self);
    self->unk95 = 0;
    if (FUN_000e23f4(DAT_003e1e84, -1))
        self->unk79 = 0;
    if (self->unk7c) {
        self->unk7c = 0;
        advance = 1;
    }
    if (self->unk80 >= 0) {
        DAT_003e95c4->turn = 0;
        DAT_003e95c4->pick = 1;
        self->stateIdx = ACTOR_STATE_NONE;
        FUN_00130af0(self, self->unk80);
        FUN_0001ef14(self, 1);
        self->active = 1;
        if (!self->unk79)
            DAT_003e47e0 = 0;
        else
            DAT_003e47dc = 0;
        self->unk8c = 1;
        self->unk80 = -1;
        self->unk7c = 1;
        return;
    }
    if (self->unk79) {
        if (DAT_00381184 == DAT_00381180 && advance && DAT_003e47dc == 0)
            self->unk8c = 0;
    } else {
        if (DAT_003e47d8 == DAT_003e47d4 && advance && DAT_003e47e0 == 0)
            self->unk8c = 0;
    }
    if (!self->unk79) {
        if ((!self->unk8c && advance) || (DAT_003e47e0 && !advance)) {
            DAT_00381188 = -1;
        } else if (self->unk7a) {
            for (int i = DAT_003e47d4 + advance; i <= SCAN_SLOT_COUNT - 1; i++) {
                ScanSlot *slot = &DAT_003e48c4[i];
                if (i < 0)
                    continue;
                if (i == SCAN_SLOT_COUNT - 1) {
                    i = -1;
                    continue;
                }
                if (slot->type == SLOT_TYPE_A && slot->count > 0) {
                    int state = FUN_001304d0(self, i);
                    if (state >= 0) {
                        DAT_003e47d4 = i;
                        DAT_00381188 = state;
                        break;
                    }
                }
            }
        }
    } else {
        if ((!self->unk8c && advance) || (DAT_003e47dc && !advance)) {
            DAT_00381188 = -1;
        } else if (self->unk7a) {
            for (int i = DAT_00381180 + advance; i <= SCAN_SLOT_COUNT - 1; i++) {
                ScanSlot *slot = &DAT_003e48c4[i];
                if (i < 0)
                    continue;
                if (i == SCAN_SLOT_COUNT - 1) {
                    i = -1;
                    continue;
                }
                if (slot->type == SLOT_TYPE_B && slot->count > 0) {
                    int state = FUN_001304d0(self, i);
                    if (state >= 0) {
                        DAT_00381180 = i;
                        DAT_00381188 = state;
                        break;
                    }
                }
            }
        }
    }
    DAT_003e95c4->turn = 0;
    DAT_003e95c4->pick = 1;
    if (DAT_00381188 >= 0) {
        self->stateIdx = ACTOR_STATE_NONE;
        FUN_00130af0(self, DAT_00381188);
        FUN_0001ef14(self, 1);
        self->active = 1;
        if (!self->unk79)
            DAT_003e47e0 = 0;
        else
            DAT_003e47dc = 0;
    } else {
        FUN_0001ef14(self, 0);
        self->active = 0;
        if (!self->unk79)
            DAT_003e47e0 = 1;
        else
            DAT_003e47dc = 1;
    }
    self->unk8c = 1;
}
