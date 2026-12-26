/* HSTMATCH module=EBOOT.BIN start=0x0026c47c end=0x0026cbac symbol=FUN_0026c47c lang=c++ rodata=0x002ca96c */
/* Reconstruction by an AI agent from the disassembly (types from src/eboot/FUN_0026bf18.cpp); exact match verified; names and types await human review. */
#include "hst/pad_state.h"

typedef unsigned char u8;

class SubBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Update();          /* slot 2 */
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual int IsOpen();           /* slot 8 */
    virtual int IsDecided();        /* slot 9 */
    virtual int Choice();           /* slot 10 */
};

class Sub1 : public SubBase {
public:
    u8 pad04[0x5c - 4];
    int kind;                       /* 0x5c */
    u8 pad60[268 - 0x60];
};

class Sub2 : public SubBase {
public:
    u8 pad[1500];
};

class Sub3 : public SubBase {
public:
    u8 pad[968];
};

class Sub4 : public SubBase {
public:
    u8 pad[136];
};

class Sub5 : public SubBase {
public:
    u8 pad[108];
};

struct Owner {
    u8 pad00[0x5c];
    int hosting;                    /* 0x5c */
    u8 pad60[0x80 - 0x60];
    int exit;                       /* 0x80 */
    u8 pad84[0x2c03 - 0x84];
    u8 closed;                      /* 0x2c03 */
};

struct MainObj {
    Owner *owner;                   /* 0 */
    Sub1 sub1;                      /* 4 */
    Sub2 sub2;                      /* 272 */
    Sub3 sub3;                      /* 1776 */
    Sub4 sub4;                      /* 2748 */
    Sub5 sub5;                      /* 2888 */
    SubBase *active;                /* 3000 */
    u8 shown;                       /* 3004 */
    u8 pad3005[11];
    int state;                      /* 3016 */
    int prevState;                  /* 3020 */
    int time;                       /* 3024 */
    int duration;                   /* 3028 */
    u8 fade;                        /* 3032 */
};

struct Layer {
    u8 pad00[0x0e];
    unsigned short flags;           /* 0x0e */
};

struct LayerList {
    u8 pad00[0x10];
    Layer **layer;                  /* 0x10 */
};

struct Scene {
    u8 pad00[0x54];
    LayerList *layers;              /* 0x54 */
    u8 pad58[0x68 - 0x58];
    int state;                      /* 0x68 */
};

extern "C" {
extern PadState *DAT_002cfc8c;
extern void *DAT_00331b88;
extern char DAT_0034179c[];
extern Scene *DAT_003415ac;
extern int DAT_0034a678;            /* game mode, changed through FUN_00234158 */
void FUN_00063d08(void *, int, float, float);
void FUN_00103628(void *, int);
int FUN_001155c0(void);
int FUN_0011564c(Scene *);
void FUN_001b1c44(void *, int);
void FUN_00234158(int *, int);
void FUN_0025d580(void *);
void FUN_0026bf18(MainObj *, int);
}

static inline bool IsHeld(int state) { return state != 0; }

static inline void Leave(int mode)
{
    FUN_00103628(DAT_003415ac, 1);
    FUN_00234158(&DAT_0034a678, mode);
}

static inline void LeaveByExit(int exit)
{
    switch (exit) {
    case 3:
        Leave(63);
        break;
    case 2:
        Leave(64);
        break;
    case 1:
    case 0:
        Leave(61);
        break;
    }
}

/* Runs the windows of the lobby: opens the next one when the user has decided, and leaves the lobby at the end. */
extern "C" void FUN_0026c47c(MainObj *self)
{
    if (self->shown) {
        switch (self->state) {
        case 0:
            break;
        case 7:
            FUN_0026bf18(self, 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            self->active->Update();
            if (self->state == 3 && self->owner->closed) {
                FUN_0026bf18(self, 1);
                return;
            }
            if (self->active->IsDecided()) {
                FUN_0026bf18(self, 6);
                break;
            }
            if (IsHeld(DAT_002cfc8c->byte8b.st2) ^ 1) {
                switch (self->state) {
                case 1:
                    if (!self->sub1.IsOpen())
                        self->shown = 0;
                    break;
                case 2:
                    if (!self->sub2.IsOpen())
                        FUN_0026bf18(self, 1);
                    break;
                case 3:
                    FUN_001b1c44(DAT_0034179c, 4);
                    FUN_0026bf18(self, 1);
                    break;
                case 4:
                    FUN_001b1c44(DAT_0034179c, 4);
                    FUN_0026bf18(self, 2);
                    break;
                }
            } else if (self->state == 3 && !(DAT_003415ac->layers->layer[0]->flags & 3) && FUN_0011564c(DAT_003415ac)) {
                self->state = 7;
                FUN_00063d08(DAT_00331b88, 15, 65535.0f, 200000.0f);
            }
            break;
        case 5:
            self->active->Update();
            if (!self->active->IsOpen())
                FUN_0026bf18(self, 1);
            else if (self->active->IsDecided())
                FUN_0026bf18(self, 6);
            break;
        case 6:
            if (self->time == self->duration - 1 && self->fade)
                FUN_00063d08(DAT_00331b88, 15, 65535.0f, 200000.0f);
            if (self->time >= self->duration) {
                switch (self->prevState) {
                case 1:
                    if (self->sub1.kind == 4) {
                        switch (self->sub1.Choice()) {
                        case 1:
                            Leave(62);
                            break;
                        case 2:
                            Leave(78);
                            break;
                        }
                    } else if (self->sub1.kind == 10) {
                        Leave(62);
                    } else {
                        switch (self->sub1.Choice()) {
                        case 0:
                            break;
                        case 1:
                            FUN_0026bf18(self, 3);
                            break;
                        case 2:
                            break;
                        }
                    }
                    break;
                case 2:
                    if (!self->owner->hosting) {
                        DAT_0034a678 = 59;
                        Leave(63);
                    } else {
                        FUN_0026bf18(self, 4);
                    }
                    break;
                case 3:
                    if (!(DAT_003415ac->layers->layer[0]->flags & 3) && DAT_003415ac->state == 6) {
                        if (FUN_001155c0())
                            self->shown = 0;
                    } else if (!self->owner->hosting) {
                        if (self->owner->closed) {
                            self->shown = 0;
                            self->state = 0;
                            FUN_00103628(&self->sub1, 1);
                            FUN_00103628(&self->sub2, 1);
                            FUN_0025d580(&self->sub3);
                            FUN_00103628(&self->sub4, 1);
                            FUN_00103628(&self->sub5, 1);
                            DAT_002cfc8c->byte8b.st2 = 0;
                        } else {
                            DAT_0034a678 = 60;
                            Leave(63);
                        }
                    } else {
                        switch (self->owner->exit) {
                        case 3:
                            DAT_0034a678 = 60;
                            Leave(63);
                            break;
                        case 2:
                            DAT_0034a678 = 60;
                            Leave(64);
                            break;
                        case 1:
                        case 0:
                            DAT_0034a678 = 60;
                            LeaveByExit(self->owner->exit);
                            break;
                        }
                    }
                    break;
                case 4:
                    LeaveByExit(self->owner->exit);
                    break;
                }
            }
            break;
        }
        self->time++;
    }
}
