/* HSTMATCH module=EBOOT.BIN start=0x0020ea40 end=0x0020ebb0 symbol=FUN_0020ea40 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define TRACK_COUNT 3
#define FLOAT_MAX_BITS 0x7f7fffff

struct Track {
    int source[3];          /* 0x00 */
    int target[3];          /* 0x0c */
};

struct Timeline {
    char pad00[0xc4];
    Track tracks[TRACK_COUNT]; /* 0xc4 */
};

struct KeyRow {
    int unk00[3];
};

struct Runner {
    char pad000[0x8a0];
    unsigned char unk8a0;
    char pad8a1[0x8a8 - 0x8a1];
    int current[TRACK_COUNT];   /* 0x8a8 */
    int counter[TRACK_COUNT];   /* 0x8b4 */
    char pad8c0[0x8e0 - 0x8c0];
    int unk8e0;
    char pad8e4[0x8f0 - 0x8e4];
    float unk8f0;
    float unk8f4;
    float unk8f8;
    int unk8fc;
};

struct Camera {
    char pad000[0x110];
    float height;           /* 0x110 */
};

struct Game {
    char pad00[0x88];
    Camera *camera;         /* 0x88 */
};

extern "C" {
extern int DAT_002efa68[TRACK_COUNT];
extern KeyRow *DAT_0034a6b0;
extern Game *DAT_003386b0;
Timeline *FUN_00215a20(Runner *self);
void FUN_0020ebb0(Runner *self, int *current, int *counter, KeyRow *keys, int *source, int *target, int kind);
int FUN_0020f540(Runner *self, int current, int counter);
int FUN_00215630(Runner *self, int value);
float FUN_00210740(Runner *self, int current, int counter);
float FUN_0020fbf0(Runner *self, int current, int counter);
}

/* Loads the tracks that ran out and prepares the values of the next step. */
extern "C" void FUN_0020ea40(Runner *self)
{
    for (int i = 0; i < TRACK_COUNT; i++) {
        if (self->counter[i] <= 0) {
            FUN_0020ebb0(self, &self->current[i], &self->counter[i], &DAT_0034a6b0[i],
                         FUN_00215a20(self)->tracks[i].source, FUN_00215a20(self)->tracks[i].target, DAT_002efa68[i]);
        }
        if (i == 0) {
            self->unk8a0 = 0;
            self->unk8e0 = FUN_0020f540(self, self->current[0], self->counter[0]);
            self->unk8e0 = FUN_00215630(self, self->unk8e0);
        }
    }
    self->unk8f0 = FUN_00210740(self, self->current[2], self->counter[2]);
    self->unk8f8 = FUN_0020fbf0(self, self->current[1], self->counter[1]);
    self->unk8f4 = -DAT_003386b0->camera->height;
    self->unk8fc = FLOAT_MAX_BITS;
    self->counter[0]--;
    self->counter[1]--;
    self->counter[2]--;
}
