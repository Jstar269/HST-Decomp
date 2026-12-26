/* HSTMATCH module=hstp_trans_main.prx start=0x0021d614 end=0x0021d7b4 symbol=FUN_0021d614 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */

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
extern const char DAT_003978bc[];
extern const char DAT_00397c60[];
extern const char DAT_003978fc[];
void FUN_002164c4(const char *, ...);
extern int DAT_00397c54[TRACK_COUNT];
extern KeyRow *DAT_003f39e0;
extern Game *DAT_003e19f0;
Timeline *FUN_002248ac(Runner *self);
void FUN_0021d7b4(Runner *self, int *current, int *counter, KeyRow *keys, int *source, int *target, int kind);
int FUN_0021e0d0(Runner *self, int current, int counter);
int FUN_002244bc(Runner *self, int value);
float FUN_0021f37c(Runner *self, int current, int counter);
float FUN_0021e7a4(Runner *self, int current, int counter);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_002164c4(DAT_003978bc, txt, DAT_003978fc, line); for (;;) {} } } while (0)

extern "C" void FUN_0021d614(Runner *self)
{
    for (int i = 0; i < TRACK_COUNT; i++) {
        if (self->counter[i] <= 0) {
            FUN_0021d7b4(self, &self->current[i], &self->counter[i], &DAT_003f39e0[i],
                         FUN_002248ac(self)->tracks[i].source, FUN_002248ac(self)->tracks[i].target, DAT_00397c54[i]);
        }
        if (i == 0) {
            HST_ASSERT(self->unk8a0, DAT_00397c60, 3160);
            self->unk8a0 = 0;
            self->unk8e0 = FUN_0021e0d0(self, self->current[0], self->counter[0]);
            self->unk8e0 = FUN_002244bc(self, self->unk8e0);
        }
    }
    self->unk8f0 = FUN_0021f37c(self, self->current[2], self->counter[2]);
    self->unk8f8 = FUN_0021e7a4(self, self->current[1], self->counter[1]);
    self->unk8f4 = -DAT_003e19f0->camera->height;
    self->unk8fc = FLOAT_MAX_BITS;
    self->counter[0]--;
    self->counter[1]--;
    self->counter[2]--;
}
