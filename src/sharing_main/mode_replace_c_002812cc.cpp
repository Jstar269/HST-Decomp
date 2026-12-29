/* HSTMATCH module=hstp_trans_main.prx start=0x002812cc end=0x00281530 symbol=FUN_002812cc lang=c++ data=0x003a6f90 */
/* Reconstruction by an AI agent (the EBOOT half ported to this module), corrected by an AI agent (Claude Code, claude-opus-5-6): records reached by index, one model class, the file's part name as a string in place; exact match verified; names and types await human review. */
#include "hst/bounce_mark.h"
#include "hst/replace_screen.h"

enum { FACE_KIND = 2 }; /* record kind that gets the face animation */

extern "C" {
extern char DAT_003b7ebc[]; /* the loader (hst/loader_obj.h) */
void FUN_00280834(const char *, ...);
void FUN_0001c5f4(void *, const char *, ...);
void FUN_0001c73c(void *);
void *FUN_00000bcc(unsigned);
B_00056b98 *FUN_00096fb0(void *);
unsigned char FUN_00097110(B_00056b98 *, int, int, int, int);
int FUN_0028a488(ReplaceScreen *, int);
int FUN_0028a85c(ReplaceScreen *, int);
void FUN_000143b0(char *, const char *, ...);
void FUN_00057ff4(B_00056b98 *, int, const char *, int, int);
void FUN_000587ac(B_00056b98 *, float, int, int);
void FUN_00059ac0(B_00056b98 *, int, int);
void FUN_00059ba8(B_00056b98 *, float, int);
void FUN_00059d68(B_00056b98 *, int);
}

/* The debug build stops here when the model was not loaded. */
#define ASSERT_LOADED(flag, line) \
    do { if (!(flag)) { FUN_00280834("assertion \"%s\" failed: file \"%s\", line %d\n", "loadflag", "Shop.cpp", line); for (;;) {} } } while (0)

static inline void SetSpeed(B_00056b98 *model, float speed)
{
    FUN_00059ba8(model, speed, -1);
    model->speed = speed;
}

static inline void SetLoop(B_00056b98 *model, unsigned char loop)
{
    FUN_00059ac0(model, loop, -1);
    model->unkc0 = loop;
}

static inline void KeepSpeed(B_00056b98 *model)
{
    FUN_00059d68(model, -1);
    model->step = model->speed;
}

/* Replaces the screen's model with the selected one of record table 2; a face record gets its animation started. */
extern "C" void FUN_002812cc(ReplaceScreen *self)
{
    char motion_name[256];
    char motion_path[256];
    int index = FUN_0028a488(self, 2);
    index += FUN_0028a85c(self, 2) * 4;
    if (self->unk180 < 0)
        return;

    const char *part = "body";
    FUN_0001c5f4(DAT_003b7ebc, "game/400_pc/%s/%s%03d%s.xb", part, part, self->recs2[index].id, "");
    if (self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    B_00056b98 *model = (B_00056b98 *)FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0)
        model = FUN_00096fb0(model);
    self->model = model;
    int loaded = FUN_00097110(model, 2, self->recs2[index].id, 0, 0);
    ASSERT_LOADED(loaded, 2037);
    FUN_0001c73c(DAT_003b7ebc);
    if (!loaded) {
        if (self->model != 0) {
            delete self->model;
            self->model = 0;
        }
        return;
    }
    if (self->recs2[index].kind == FACE_KIND) {
        FUN_0001c5f4(DAT_003b7ebc, "menu/pc/face/anim%03d.xb", 0);
        FUN_000143b0(motion_name, "chrm_pc%02d_00", 0);
        FUN_000143b0(motion_path, "data/chara/menu_motion/%02d/%s.i3m", 0, motion_name);
        FUN_00057ff4(self->model, 0, motion_path, 0, 0);
        FUN_000587ac(self->model, 0.0f, 0, 0);
        SetSpeed(self->model, 1.0f);
        SetLoop(self->model, 1);
        KeepSpeed(self->model);
        FUN_0001c73c(DAT_003b7ebc);
    }
}
