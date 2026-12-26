/* HSTMATCH module=EBOOT.BIN start=0x001237e0 end=0x00123c94 symbol=FUN_001237e0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

extern CamEnv *DAT_00340284;
extern void *DAT_00338b44;
extern CamGame *DAT_003386b0;
extern unsigned DAT_00310fc8;       /* seed of the global generator */
extern const int DAT_002da1b0;          /* chance in percent */
extern const int DAT_002da1b4;
extern int DAT_0033b494;            /* slot of the last camera of the first kind */
extern int DAT_0033b498;
extern int DAT_0033b49c;            /* no camera of the second kind was found */
extern int DAT_0033b4a0;            /* no camera of the first kind was found */
extern int DAT_002da1a0;            /* slot of the last camera of the second kind */
extern int DAT_002da1a4;
extern int DAT_002da1a8;            /* state to switch to */
extern ScanSlot DAT_0033b584[SCAN_SLOT_COUNT];

extern "C" {
void FUN_00216208(int);
int FUN_00125230(ActorState *);
int FUN_000de208(void *, int);
void FUN_001258bc(ActorState *, int);
void FUN_0001f1fc(ActorState *, int);
int FUN_001252fc(ActorState *, int);
}

static inline int NextRandom()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}

extern "C" void FUN_001237e0(ActorState *self)
{
    int advance;
    int chance = DAT_002da1b0;
    advance = self->unk7a;
    if (DAT_00340284->unkf2)
        chance = DAT_002da1b4;
    self->unk90 = DAT_003386b0->scene->time;
    self->unk60 = 0.0f;
    self->unk64 = 0.0f;
    FUN_00216208(self->unk54);
    self->unk94 = (self->unk95 || NextRandom() % 100 < chance) && FUN_00125230(self);
    self->unk95 = 0;
    if (FUN_000de208(DAT_00338b44, -1))
        self->unk79 = 0;
    if (self->unk7c) {
        self->unk7c = 0;
        advance = 1;
    }
    if (self->unk80 >= 0) {
        DAT_00340284->turn = 0;
        DAT_00340284->pick = 1;
        self->stateIdx = ACTOR_STATE_NONE;
        FUN_001258bc(self, self->unk80);
        FUN_0001f1fc(self, 1);
        self->active = 1;
        if (!self->unk79)
            DAT_0033b4a0 = 0;
        else
            DAT_0033b49c = 0;
        self->unk8c = 1;
        self->unk80 = -1;
        self->unk7c = 1;
        return;
    }
    if (self->unk79) {
        if (DAT_002da1a4 == DAT_002da1a0 && advance && DAT_0033b49c == 0)
            self->unk8c = 0;
    } else {
        if (DAT_0033b498 == DAT_0033b494 && advance && DAT_0033b4a0 == 0)
            self->unk8c = 0;
    }
    if (!self->unk79) {
        if ((!self->unk8c && advance) || (DAT_0033b4a0 && !advance)) {
            DAT_002da1a8 = -1;
        } else if (self->unk7a) {
            for (int i = DAT_0033b494 + advance; i <= SCAN_SLOT_COUNT - 1; i++) {
                ScanSlot *slot = &DAT_0033b584[i];
                if (i < 0)
                    continue;
                if (i == SCAN_SLOT_COUNT - 1) {
                    i = -1;
                    continue;
                }
                if (slot->type == SLOT_TYPE_A && slot->count > 0) {
                    int state = FUN_001252fc(self, i);
                    if (state >= 0) {
                        DAT_0033b494 = i;
                        DAT_002da1a8 = state;
                        break;
                    }
                }
            }
        }
    } else {
        if ((!self->unk8c && advance) || (DAT_0033b49c && !advance)) {
            DAT_002da1a8 = -1;
        } else if (self->unk7a) {
            for (int i = DAT_002da1a0 + advance; i <= SCAN_SLOT_COUNT - 1; i++) {
                ScanSlot *slot = &DAT_0033b584[i];
                if (i < 0)
                    continue;
                if (i == SCAN_SLOT_COUNT - 1) {
                    i = -1;
                    continue;
                }
                if (slot->type == SLOT_TYPE_B && slot->count > 0) {
                    int state = FUN_001252fc(self, i);
                    if (state >= 0) {
                        DAT_002da1a0 = i;
                        DAT_002da1a8 = state;
                        break;
                    }
                }
            }
        }
    }
    DAT_00340284->turn = 0;
    DAT_00340284->pick = 1;
    if (DAT_002da1a8 >= 0) {
        self->stateIdx = ACTOR_STATE_NONE;
        FUN_001258bc(self, DAT_002da1a8);
        FUN_0001f1fc(self, 1);
        self->active = 1;
        if (!self->unk79)
            DAT_0033b4a0 = 0;
        else
            DAT_0033b49c = 0;
    } else {
        FUN_0001f1fc(self, 0);
        self->active = 0;
        if (!self->unk79)
            DAT_0033b4a0 = 1;
        else
            DAT_0033b49c = 1;
    }
    self->unk8c = 1;
}
