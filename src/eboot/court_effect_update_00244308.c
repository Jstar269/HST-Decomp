/* HSTMATCH module=EBOOT.BIN start=0x00244308 end=0x002444b0 symbol=FUN_00244308 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, restarting from wip/court_effect_update_00244308.c (lane dsn7): the goto into the second block is a switch with the cars case falling through into the radio-helicopter case; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Court effect object: only the fields this update uses. */
struct GlobalSeedHolder {
    char pad[0x1360];
    int seed;           /* 0x1360 linear-congruential state (0x343fd, 0x269ec3) */
};

struct CourtEffect_00244308 {
    char pad000[0x260];
    int kind;           /* 0x260 effect kind: 11 and 31 play the ambient set, 32 only the last sound */
    char pad264[0x280 - 0x264];
    char pos[0x2d8 - 0x280]; /* 0x280 emitter position handed to FUN_001b2218 */
    int handle;         /* 0x2d8 playing-sound handle */
    char pad2dc[0x300 - 0x2dc];
    unsigned char active; /* 0x300 */
};

extern struct GlobalSeedHolder *DAT_003402a0;
extern char DAT_0034179c[];
extern const char DAT_002f8458[];
extern const char DAT_002f8464[];
extern const char DAT_002f8470[];

extern int FUN_001b1f7c(void *sys, int handle);
extern int FUN_001b28f0(void *sys, const char *name);
extern int FUN_001b2218(void *sys, void *handle_ptr, void *pos, int a3, int t0);

/* Once per update while active: kinds 11 and 31 first roll a 1-in-300 one-shot sound from the global random state
   and keep a looping sound alive (restart it when its handle is gone); kind 32, and the end of 11/31, keep the
   second looping sound alive the same way. Names provisional. */
void FUN_00244308(struct CourtEffect_00244308 *self)
{
    if (self->active != 0) {
        switch (self->kind) {
        case 11:
        case 31: {
            int seed = DAT_003402a0->seed * 0x343fd + 0x269ec3;
            DAT_003402a0->seed = seed;
            if (((seed >> 16) & 0x7fff) % 300 == 0) {
                int one_shot = FUN_001b28f0(DAT_0034179c, DAT_002f8458);
                FUN_001b2218(DAT_0034179c, &one_shot, &self->pos, 0, 0);
            }
            if (FUN_001b1f7c(DAT_0034179c, self->handle) == 0) {
                self->handle = FUN_001b28f0(DAT_0034179c, DAT_002f8464);
                FUN_001b2218(DAT_0034179c, &self->handle, &self->pos, 0, 0);
            } else {
                FUN_001b2218(DAT_0034179c, &self->handle, &self->pos, 0, 0);
            }
        }
        case 32:
            if (FUN_001b1f7c(DAT_0034179c, self->handle) == 0) {
                self->handle = FUN_001b28f0(DAT_0034179c, DAT_002f8470);
                FUN_001b2218(DAT_0034179c, &self->handle, &self->pos, 0, 0);
            } else {
                FUN_001b2218(DAT_0034179c, &self->handle, &self->pos, 0, 0);
            }
        }
    }
}
