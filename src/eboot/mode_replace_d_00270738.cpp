/* HSTMATCH module=EBOOT.BIN start=0x00270738 end=0x002708ac symbol=FUN_00270738 lang=c++ */
/* Reconstruction by an AI agent: port of mode_replace_c_00281804.cpp from the other module, addresses taken from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/replace_screen.h"

struct ReplaceRec4 {
    char pad00[8];
    int id;
    char pad0c[0x24];
};

struct ReplaceVec4 {
    ReplaceRec4 *data;
    int size;
    int cap;
};

struct ReplaceScreen4 {
    char pad00[0x90];
    ReplaceVec4 recs4;
    char pad9c[0xf0 - 0x9c];
    void *model;
    char padf4[0x180 - 0xf4];
    int unk180;
};

extern "C" {
extern u8 DAT_002fe2d0;
extern u8 DAT_002fe330;
extern char DAT_002fe2b4[];
extern char DAT_0030ebf4[];
extern int FUN_00000bcc(unsigned);
extern void FUN_0001ca58(void *, const char *, ...);
extern void FUN_0001cb88(void *);
extern int FUN_00094fa4(int);
extern unsigned char FUN_00095104(u32, int, int, int, int);
extern int FUN_002791a4(ReplaceScreen4 *, int);
extern u32 FUN_00279578(ReplaceScreen4 *, int);
}

#define HST_ASSERT(cond, txt, line) ((void)0)

struct ModelA { virtual ~ModelA(); };
struct ModelB { virtual ~ModelB(); };

static inline ReplaceRec4 *RecAt(ReplaceVec4 *v, int i) { return &v->data[i]; }

extern "C" void FUN_00270738(ReplaceScreen4 *self)
{
    unsigned char loaded;
    int rec_off;
    int model;
    u32 model_arg;
    int *old;

    rec_off = FUN_002791a4(self, 4);
    model = FUN_00279578(self, 4);
    rec_off = rec_off + model * 4;
    if (self->unk180 < 0) {
        return;
    }
    {
        void *dup;
        dup = &DAT_002fe330;
        FUN_0001ca58(&DAT_0030ebf4, DAT_002fe2b4, dup, dup,
                     RecAt(&self->recs4, rec_off)->id / 10, &DAT_002fe2d0);
    }
    old = (int *)self->model;
    if (old != (int *)0x0) {
        delete ((ModelA *)(old));
        self->model = 0;
    }
    model = FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0) {
        model = FUN_00094fa4(model);
    }
    self->model = (void *)model;
    model_arg = model;
    loaded = FUN_00095104(model_arg, 5, RecAt(&self->recs4, rec_off)->id / 10, 0, 0);
    HST_ASSERT(loaded, "loadflag", 2144);
    if (!loaded && self->model) {
        delete (ModelB *)self->model;
        self->model = 0;
    }
    FUN_0001cb88(&DAT_0030ebf4);
}
