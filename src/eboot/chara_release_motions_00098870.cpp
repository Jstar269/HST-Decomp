/* HSTMATCH module=EBOOT.BIN start=0x00098870 end=0x00098a0c symbol=FUN_00098870 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, counterpart of chara_load_motions_00097d64.cpp; exact match verified; names and types await human review. */

enum {
    MOTION_COUNT = 0x115,      /* entries in the motion table */
    COMMON_SET_COUNT = 2       /* common motion sets (two variants) */
};

struct Motion;

struct MotionEntry {        /* 16 bytes, table at DAT_002beb78 */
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
extern Game *DAT_003386b0;
extern const MotionEntry DAT_002beb78[];
extern int DAT_00338770;                            /* characters that use the common sets */
extern Motion **DAT_00338774[COMMON_SET_COUNT];     /* the common sets */
void FUN_001b5594(Hud *, int slot);
void FUN_00093024(Model *);
void FUN_0009306c(Model *);
void FUN_00057730(Anim *);
void FUN_00055e48(Motion *, int flag);              /* deleting destructor */
void FUN_000009e4(void *);                          /* operator delete[] */
}

/* Releases a character's motions; the last character also releases the common sets. */
extern "C" void FUN_00098870(Chara *self)
{
    if (DAT_003386b0 != 0 && DAT_003386b0->hud != 0)
        FUN_001b5594(DAT_003386b0->hud, self->slot);
    bool loaded = self->motions.size != 0;
    FUN_00093024(self->model);
    FUN_0009306c(self->model);
    FUN_00057730(&self->anim);
    self->anim.Unload();
    for (int i = 0; i < self->motions.size; i++) {
        if (DAT_002beb78[i].common) {
            self->motions.data[i] = 0;
        } else if (self->motions.data[i] != 0) {
            FUN_00055e48(self->motions.data[i], 1);
            self->motions.data[i] = 0;
        }
    }
    self->motions.clear();
    if (loaded) {
        DAT_00338770--;
        if (DAT_00338770 == 0) {
            for (unsigned set = 0; set < COMMON_SET_COUNT; set++) {
                for (int i = 0; i < MOTION_COUNT; i++) {
                    if (DAT_00338774[set][i] != 0) {
                        FUN_00055e48(DAT_00338774[set][i], 1);
                        DAT_00338774[set][i] = 0;
                    }
                }
                if (DAT_00338774[set] != 0) {
                    FUN_000009e4(DAT_00338774[set]);
                    DAT_00338774[set] = 0;
                }
            }
        }
    }
}
