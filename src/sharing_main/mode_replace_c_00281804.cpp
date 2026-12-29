/* HSTMATCH module=hstp_trans_main.prx start=0x00281804 end=0x002819a8 symbol=FUN_00281804 lang=c++ data=0x003a7058 */
/* Reconstruction by an AI agent (the EBOOT half ported to this module), corrected by an AI agent (Claude Code, claude-opus-5-6): records reached by index, one model class, the file's part name as a string in place; exact match verified; names and types await human review. */
#include "hst/bounce_mark.h"
#include "hst/replace_screen.h"

extern "C" {
extern const char DAT_003a6f98[]; /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_003a6fb4[]; /* "" */
extern const char DAT_003a6fb8[]; /* assertion "%s" failed: file "%s", line %d */
extern const char DAT_003a6fe4[]; /* loadflag */
extern const char DAT_003a6ff0[]; /* Shop.cpp */
extern char DAT_003b7ebc[]; /* the loader (hst/loader_obj.h) */
void FUN_00280834(const char *, ...);
void FUN_0001c5f4(void *, const char *, ...);
void FUN_0001c73c(void *);
void *FUN_00000bcc(unsigned);
B_00056b98 *FUN_00096fb0(void *);
unsigned char FUN_00097110(B_00056b98 *, int, int, int, int);
int FUN_0028a488(ReplaceScreen *, int);
int FUN_0028a85c(ReplaceScreen *, int);
}

/* The debug build stops here when the model was not loaded. */
#define ASSERT_LOADED(flag, line) \
    do { if (!(flag)) { FUN_00280834(DAT_003a6fb8, DAT_003a6fe4, DAT_003a6ff0, line); for (;;) {} } } while (0)

/* Replaces the screen's model with the selected one of record table 4. */
extern "C" void FUN_00281804(ReplaceScreen *self)
{
    int index = FUN_0028a488(self, 4);
    index += FUN_0028a85c(self, 4) * 4;
    if (self->unk180 < 0)
        return;

    const char *part = "racket";
    FUN_0001c5f4(DAT_003b7ebc, DAT_003a6f98, part, part, self->recs4[index].id / 10, DAT_003a6fb4);
    if (self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    B_00056b98 *model = (B_00056b98 *)FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0)
        model = FUN_00096fb0(model);
    self->model = model;
    unsigned char loaded = FUN_00097110(model, 5, self->recs4[index].id / 10, 0, 0);
    ASSERT_LOADED(loaded, 2144);
    if (!loaded && self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    FUN_0001c73c(DAT_003b7ebc);
}
