/* HSTMATCH module=hstp_trans_main.prx start=0x00254510 end=0x002546b8 symbol=FUN_00254510 lang=c99 */
/* Reconstruction by an AI agent: port of court_effect_update_00244308.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Court effect object: only the fields this update uses. */
struct GlobalSeedHolder {
    char pad[0x1360];
    int seed;           /* 0x1360 linear-congruential state (0x343fd, 0x269ec3) */
};

struct CourtEffect_00254510 {
    char pad000[0x260];
    int kind;           /* 0x260 effect kind: 11 and 31 play the ambient set, 32 only the last sound */
    char pad264[0x280 - 0x264];
    char pos[0x2d8 - 0x280]; /* 0x280 emitter position handed to FUN_001c02ac */
    int handle;         /* 0x2d8 playing-sound handle */
    char pad2dc[0x300 - 0x2dc];
    unsigned char active; /* 0x300 */
};

extern struct GlobalSeedHolder *DAT_003e95e0;
extern char DAT_003eaad8[];
extern const char DAT_003a0e30[];
extern const char DAT_003a0e3c[];
extern const char DAT_003a0e48[];

extern int FUN_001c0010(void *sys, int handle);
extern int FUN_001c0984(void *sys, const char *name);
extern int FUN_001c02ac(void *sys, void *handle_ptr, void *pos, int a3, int t0);

/* Once per update while active: kinds 11 and 31 first roll a 1-in-300 one-shot sound from the global random state
   and keep a looping sound alive (restart it when its handle is gone); kind 32, and the end of 11/31, keep the
   second looping sound alive the same way. Names provisional. */
void FUN_00254510(struct CourtEffect_00254510 *self)
{
    if (self->active != 0) {
        switch (self->kind) {
        case 11:
        case 31: {
            int seed = DAT_003e95e0->seed * 0x343fd + 0x269ec3;
            DAT_003e95e0->seed = seed;
            if (((seed >> 16) & 0x7fff) % 300 == 0) {
                int one_shot = FUN_001c0984(DAT_003eaad8, DAT_003a0e30);
                FUN_001c02ac(DAT_003eaad8, &one_shot, &self->pos, 0, 0);
            }
            if (FUN_001c0010(DAT_003eaad8, self->handle) == 0) {
                self->handle = FUN_001c0984(DAT_003eaad8, DAT_003a0e3c);
                FUN_001c02ac(DAT_003eaad8, &self->handle, &self->pos, 0, 0);
            } else {
                FUN_001c02ac(DAT_003eaad8, &self->handle, &self->pos, 0, 0);
            }
        }
        case 32:
            if (FUN_001c0010(DAT_003eaad8, self->handle) == 0) {
                self->handle = FUN_001c0984(DAT_003eaad8, DAT_003a0e48);
                FUN_001c02ac(DAT_003eaad8, &self->handle, &self->pos, 0, 0);
            } else {
                FUN_001c02ac(DAT_003eaad8, &self->handle, &self->pos, 0, 0);
            }
        }
    }
}
