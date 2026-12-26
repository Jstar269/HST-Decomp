/* HSTMATCH module=hstp_trans_main.prx start=0x0009aa88 end=0x0009ac50 symbol=FUN_0009aa88 lang=c++ */
/* Reconstruction by an AI agent: port of chara_release_motions_00098870.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

enum {
    MOTION_COUNT = 0x115,      /* entries in the motion table */
    COMMON_SET_COUNT = 2       /* common motion sets (two variants) */
};

struct Motion;

struct MotionEntry {        /* 16 bytes, table at DAT_002ceb64 */
    signed char loop;
    signed char common;     /* the motion comes from a common set */
    char pad02[14];
};

struct Anim {
    virtual void d0();
    virtual void d1();
    virtual void Load(const char *path, int a, int b, int c, int d, int e);
    virtual void Unload();
};

struct Alloc {};

struct MotionVec {
    Motion **data;
    unsigned size;
    unsigned cap;

    void shrink(int n, Alloc) { size -= n; }
    void clear() { shrink(size, Alloc()); }
};

struct Model;
struct Hud;

struct Game {
    char pad00[0xa8];
    Hud *hud;               /* 0xa8 */
};

struct Chara {
    char pad000[0x148];
    int slot;               /* 0x148 */
    char pad14c[0x5bc - 0x14c];
    Model *model;           /* 0x5bc */
    MotionVec motions;      /* 0x5c0 */
    char pad5cc[0x5d0 - 0x5cc];
    Anim anim;              /* 0x5d0 */
};

extern "C" {
void FUN_00097e3c(const char *format, ...);
extern const char DAT_0037a6cc[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0037a704[];   /* source file name */
extern const char DAT_0037a964[];   /* "s_CommonMotionRefCount > 0" */
extern Game *DAT_003e19f0;
extern const MotionEntry DAT_002ceb64[];
extern int DAT_003e1ab0;                            /* characters that use the common sets */
extern Motion **DAT_003e1ab4[COMMON_SET_COUNT];     /* the common sets */
void FUN_001c31a8(Hud *, int slot);
void FUN_00094eb8(Model *);
void FUN_00094f00(Model *);
void FUN_00058384(Anim *);
void FUN_000569f4(Motion *, int flag);              /* deleting destructor */
void FUN_000009e4(void *);                          /* operator delete[] */
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line); for (;;) {} } } while (0)

/* Releases a character's motions; the last character also releases the common sets. */
extern "C" void FUN_0009aa88(Chara *self)
{
    if (DAT_003e19f0 != 0 && DAT_003e19f0->hud != 0)
        FUN_001c31a8(DAT_003e19f0->hud, self->slot);
    bool loaded = self->motions.size != 0;
    FUN_00094eb8(self->model);
    FUN_00094f00(self->model);
    FUN_00058384(&self->anim);
    self->anim.Unload();
    for (int i = 0; i < self->motions.size; i++) {
        if (DAT_002ceb64[i].common) {
            self->motions.data[i] = 0;
        } else if (self->motions.data[i] != 0) {
            FUN_000569f4(self->motions.data[i], 1);
            self->motions.data[i] = 0;
        }
    }
    self->motions.clear();
    if (loaded) {
        HST_ASSERT(DAT_003e1ab0 > 0, DAT_0037a964, 2328);
        DAT_003e1ab0--;
        if (DAT_003e1ab0 == 0) {
            for (unsigned set = 0; set < COMMON_SET_COUNT; set++) {
                for (int i = 0; i < MOTION_COUNT; i++) {
                    if (DAT_003e1ab4[set][i] != 0) {
                        FUN_000569f4(DAT_003e1ab4[set][i], 1);
                        DAT_003e1ab4[set][i] = 0;
                    }
                }
                if (DAT_003e1ab4[set] != 0) {
                    FUN_000009e4(DAT_003e1ab4[set]);
                    DAT_003e1ab4[set] = 0;
                }
            }
        }
    }
}
