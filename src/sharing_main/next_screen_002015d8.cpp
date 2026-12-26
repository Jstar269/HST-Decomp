/* HSTMATCH module=hstp_trans_main.prx start=0x002015d8 end=0x00201c30 symbol=FUN_002015d8 lang=c++ rodata=0x002d9498 helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of next_screen_001f3144.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

#define SCREEN_COUNT 13
#define SCREEN_ORDER DAT_002d9464
#define SCREEN_END 20

struct Prize {
    char pad0000[0x40];
    int screen;            /* 0x040 */
    char pad0044[0x3cc - 0x44];
    int player;            /* 0x3cc */
    char pad03d0[0x596 - 0x3d0];
    u8 unk596;             /* 0x596 one flag for each screen that has something to show */
    u8 unk597;
    u8 unk598;
    u8 unk599;
    u8 unk59a;
    char pad059b[2];
    u8 unk59d;
    u8 unk59e;
    u8 unk59f;
    u8 unk5a0;
    u8 unk5a1;
    u8 unk5a2;
    u8 unk5a3;
    u8 unk5a4;
};

struct Slot {
    char pad00[0xec];
    u8 unkec;              /* 0xec */
    char paded[0x120 - 0xed];
};

struct Setup {
    u8 mode;               /* 0x00 */
    char pad01[0x18 - 1];
    Slot slot[4];          /* 0x18 */
};

extern "C" {
extern const int DAT_002d9464[SCREEN_COUNT]; /* the screens in the order they are shown */
extern Setup DAT_003eaaf0;
extern int DAT_003f39a8;
extern const char DAT_003963d4[], DAT_003968ac[], DAT_00396428[]; /* "assertion ... failed" */
static void FUN_001fbc18(...) {}
void FUN_00208a44(Prize *);
void FUN_00209128(Prize *);
}


static inline int Screen(unsigned i) { return SCREEN_ORDER[i]; }

/* Number of the next screen after the match that has something to show, in the present game mode. */
extern "C" int FUN_002015d8(Prize *self, int, int keep)
{
    int next = SCREEN_END;
    bool found = false;
    int current = -1;
    for (unsigned i = 0; i < SCREEN_COUNT; i++) {
        if (self->screen == SCREEN_ORDER[i]) {
            current = i;
            break;
        }
    }
    if (!(current >= 0)) {
        FUN_001fbc18(DAT_003963d4, DAT_003968ac, DAT_00396428, 4131);
        for (;;) {
        }
    }
    bool single = false;
    if (DAT_003eaaf0.mode == 1)
        single = true;
    switch (DAT_003f39a8) {
    case 0:
        for (unsigned i = current + 1; i < SCREEN_COUNT; i++) {
            const int *id = &SCREEN_ORDER[i];
            switch (*id) {
            case 5:
                if (self->unk599) {
                    next = *id;
                    found = true;
                }
                break;
            case 6:
                if (self->unk597) {
                    next = *id;
                    found = true;
                }
                break;
            case 7:
                if (self->unk598) {
                    next = *id;
                    found = true;
                }
                break;
            case 8:
                if (self->unk59e) {
                    next = *id;
                    found = true;
                }
                break;
            case 9:
                if (self->unk59a) {
                    next = *id;
                    found = true;
                }
                break;
            case 10:
                if (self->unk59d) {
                    next = *id;
                    found = true;
                }
                break;
            case 11:
                if (!self->unk5a4 && !self->unk5a3) {
                    if (keep == 0) {
                        FUN_00208a44(self);
                        FUN_00209128(self);
                    }
                    if (self->unk59f) {
                        next = SCREEN_ORDER[i];
                        found = true;
                    }
                }
                break;
            case 12:
                if (self->unk5a0) {
                    next = *id;
                    found = true;
                }
                break;
            case 13:
                if (self->unk5a1) {
                    next = *id;
                    found = true;
                }
                break;
            }
            if (found)
                break;
        }
        break;
    case 42:
    case 49:
        for (unsigned i = current + 1; i < SCREEN_COUNT; i++) {
            const int *id = &SCREEN_ORDER[i];
            switch (*id) {
            case 14:
                if (self->unk5a3) {
                    next = *id;
                    found = true;
                }
                break;
            case 16:
                if (self->unk596) {
                    next = *id;
                    found = true;
                }
                break;
            case 15:
                if (self->unk5a4) {
                    next = *id;
                    found = true;
                }
                break;
            case 5:
                if (!single && self->unk599) {
                    next = *id;
                    found = true;
                }
                break;
            case 7:
                if (self->unk598) {
                    next = *id;
                    found = true;
                }
                break;
            case 8:
                if (!DAT_003eaaf0.slot[self->player].unkec && self->unk59e) {
                    next = *id;
                    found = true;
                }
                break;
            case 9:
                if (self->unk59a) {
                    next = *id;
                    found = true;
                }
                break;
            case 10:
                if (self->unk59d) {
                    next = *id;
                    found = true;
                }
                break;
            case 11:
                if (!self->unk5a4 && !self->unk5a3) {
                    if (keep == 0) {
                        FUN_00208a44(self);
                        FUN_00209128(self);
                    }
                    if (self->unk59f) {
                        next = SCREEN_ORDER[i];
                        found = true;
                    }
                }
                break;
            case 12:
                if (self->unk5a0) {
                    next = *id;
                    found = true;
                }
                break;
            case 13:
                if (self->unk5a1) {
                    next = *id;
                    found = true;
                }
                break;
            }
            if (found)
                break;
        }
        break;
    case 53:
        break;
    case 68:
        for (unsigned i = current + 1; i < SCREEN_COUNT; i++) {
            const int *id = &SCREEN_ORDER[i];
            switch (*id) {
            case 5:
            case 8:
            case 10:
                break;
            case 6:
                if (!single && self->unk597) {
                    next = *id;
                    found = true;
                }
                break;
            case 7:
                if (self->unk598) {
                    next = *id;
                    found = true;
                }
                break;
            case 9:
                if (self->unk59a) {
                    next = *id;
                    found = true;
                }
                break;
            case 11:
                if (keep == 0) {
                    FUN_00208a44(self);
                    FUN_00209128(self);
                }
                if (self->unk59f) {
                    next = SCREEN_ORDER[i];
                    found = true;
                }
                break;
            }
            if (found)
                break;
        }
        break;
    case 87:
        for (unsigned i = current + 1; i < SCREEN_COUNT; i++) {
            const int *id = &SCREEN_ORDER[i];
            switch (*id) {
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (self->unk59e) {
                    next = *id;
                    found = true;
                }
                break;
            case 9:
                if (self->unk59a) {
                    next = *id;
                    found = true;
                }
                break;
            case 10:
                if (self->unk59d) {
                    next = *id;
                    found = true;
                }
                break;
            case 11:
                if (keep == 0) {
                    FUN_00208a44(self);
                    FUN_00209128(self);
                }
                if (self->unk59f) {
                    next = SCREEN_ORDER[i];
                    found = true;
                }
                break;
            }
            if (found)
                break;
        }
        break;
    }
    return next;
}
