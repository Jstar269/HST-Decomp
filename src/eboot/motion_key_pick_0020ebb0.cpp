/* HSTMATCH module=EBOOT.BIN start=0x0020ebb0 end=0x0020edac symbol=FUN_0020ebb0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define LIST_SIZE 256

/* Motion key that can be chosen. */
struct MotionKey {
    short id;               /* 0x00 */
    short unk02[4];
    short frames;           /* 0x0a */
};

struct KeyRow;
struct Runner;

struct RunnerStats {
    char pad00[0x98];
    float luck;             /* 0x98 */
};

extern "C" {
extern const float DAT_002efa74;    /* lowest luck */
unsigned FUN_0001342c(void);
int FUN_0020edac(Runner *self, MotionKey **list, int rare, KeyRow *keys, int *source, int *target, int kind);
RunnerStats *FUN_00215a20(Runner *self);
RunnerStats *FUN_00215a58(Runner *self);
}

static inline float Max(const float &a, const float &b)
{
    return a > b ? a : b;
}

/* Random number from 0 to 1. */
static inline float Random()
{
    return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800);
}

/* Picks a random key for a track: a rare one with a chance of `luck` percent, else a normal one. */
extern "C" void FUN_0020ebb0(Runner *self, int *id, int *frames, KeyRow *keys, int *source, int *target, int kind)
{
    MotionKey *list[LIST_SIZE];
    int count = 0;
    float luck = Max(DAT_002efa74, FUN_00215a58(self)->luck + FUN_00215a20(self)->luck);
    bool rare = Random() < 0.01f * luck;
    if (rare == true) {
        count = FUN_0020edac(self, list, rare, keys, source, target, kind);
    }
    if (count == 0) {
        count = FUN_0020edac(self, list, 0, keys, source, target, kind);
    }
    int index = (int)(count * Random());
    *id = list[index]->id;
    *frames = list[index]->frames;
    if (*frames == 0) {
        *frames = (int)(1.0f + 2.3283064e-09f * (float)(int)(FUN_0001342c() & 0xfffff800));
    }
}
