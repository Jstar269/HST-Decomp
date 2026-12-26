/* HSTMATCH module=hstp_trans_main.prx start=0x00281804 end=0x002819a8 symbol=FUN_00281804 lang=c++ */
/* Reconstruction by an AI agent: port of mode_replace_b_00281698.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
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
extern const char DAT_003a6fb8[];
extern const char DAT_003a6fe4[];
extern const char DAT_003a6ff0[];
extern u8 DAT_003a6fb4;
extern u8 DAT_003a7058;
extern char DAT_003a6f98[];
extern char DAT_003b7ebc[];
extern void FUN_00280834(const char *, ...);
extern int FUN_00000bcc(unsigned);
extern void FUN_0001c5f4(void *, const char *, ...);
extern void FUN_0001c73c(void *);
extern int FUN_00096fb0(int);
extern unsigned char FUN_00097110(u32, int, int, int, int);
extern int FUN_0028a488(ReplaceScreen4 *, int);
extern u32 FUN_0028a85c(ReplaceScreen4 *, int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00280834(DAT_003a6fb8, txt, DAT_003a6ff0, line); for (;;) {} } } while (0)

struct ModelA { virtual ~ModelA(); };
struct ModelB { virtual ~ModelB(); };

static inline ReplaceRec4 *RecAt(ReplaceVec4 *v, int i) { return &v->data[i]; }

extern "C" void FUN_00281804(ReplaceScreen4 *self)
{
    unsigned char loaded;
    int rec_off;
    int model;
    u32 model_arg;
    int *old;

    rec_off = FUN_0028a488(self, 4);
    model = FUN_0028a85c(self, 4);
    rec_off = rec_off + model * 4;
    if (self->unk180 < 0) {
        return;
    }
    {
        void *dup;
        dup = &DAT_003a7058;
        FUN_0001c5f4(&DAT_003b7ebc, DAT_003a6f98, dup, dup,
                     RecAt(&self->recs4, rec_off)->id / 10, &DAT_003a6fb4);
    }
    old = (int *)self->model;
    if (old != (int *)0x0) {
        delete ((ModelA *)(old));
        self->model = 0;
    }
    model = FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0) {
        model = FUN_00096fb0(model);
    }
    self->model = (void *)model;
    model_arg = model;
    loaded = FUN_00097110(model_arg, 5, RecAt(&self->recs4, rec_off)->id / 10, 0, 0);
    HST_ASSERT(loaded, DAT_003a6fe4, 2144);
    if (!loaded && self->model) {
        delete (ModelB *)self->model;
        self->model = 0;
    }
    FUN_0001c73c(&DAT_003b7ebc);
}
