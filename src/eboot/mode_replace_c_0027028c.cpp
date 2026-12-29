/* HSTMATCH module=EBOOT.BIN start=0x0027028c end=0x002704c0 symbol=FUN_0027028c lang=c++ data=0x002fe2ac */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): records reached by index, one model class, the file's part name as a string in place; exact match verified; names and types await human review. */
#include "hst/bounce_mark.h"
#include "hst/replace_screen.h"

enum { FACE_KIND = 2 }; /* record kind that gets the face animation */

extern "C" {
extern char DAT_0030ebf4[]; /* the loader (hst/loader_obj.h) */
void FUN_0001ca58(void *, const char *, ...);
void FUN_0001cb88(void *);
void *FUN_00000bcc(unsigned);
B_00056b98 *FUN_00094fa4(void *);
unsigned char FUN_00095104(B_00056b98 *, int, int, int, int);
int FUN_002791a4(ReplaceScreen *, int);
int FUN_00279578(ReplaceScreen *, int);
void FUN_000143b0(char *, const char *, ...);
void FUN_000573a0(B_00056b98 *, int, const char *, int, int);
void FUN_00057b58(B_00056b98 *, float, int, int);
void FUN_00058ddc(B_00056b98 *, int, int);
void FUN_00058ec4(B_00056b98 *, float, int);
void FUN_00059084(B_00056b98 *, int);
}

static inline void SetSpeed(B_00056b98 *model, float speed)
{
    FUN_00058ec4(model, speed, -1);
    model->speed = speed;
}

static inline void SetLoop(B_00056b98 *model, unsigned char loop)
{
    FUN_00058ddc(model, loop, -1);
    model->unkc0 = loop;
}

static inline void KeepSpeed(B_00056b98 *model)
{
    FUN_00059084(model, -1);
    model->step = model->speed;
}

/* Replaces the screen's model with the selected one of record table 2; a face record gets its animation started. */
extern "C" void FUN_0027028c(ReplaceScreen *self)
{
    char motion_name[256];
    char motion_path[256];
    int index = FUN_002791a4(self, 2);
    index += FUN_00279578(self, 2) * 4;
    if (self->unk180 < 0)
        return;

    const char *part = "body";
    FUN_0001ca58(DAT_0030ebf4, "game/400_pc/%s/%s%03d%s.xb", part, part, self->recs2[index].id, "");
    if (self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    B_00056b98 *model = (B_00056b98 *)FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0)
        model = FUN_00094fa4(model);
    self->model = model;
    int loaded = FUN_00095104(model, 2, self->recs2[index].id, 0, 0);
    FUN_0001cb88(DAT_0030ebf4);
    if (!loaded) {
        if (self->model != 0) {
            delete self->model;
            self->model = 0;
        }
        return;
    }
    if (self->recs2[index].kind == FACE_KIND) {
        FUN_0001ca58(DAT_0030ebf4, "menu/pc/face/anim%03d.xb", 0);
        FUN_000143b0(motion_name, "chrm_pc%02d_00", 0);
        FUN_000143b0(motion_path, "data/chara/menu_motion/%02d/%s.i3m", 0, motion_name);
        FUN_000573a0(self->model, 0, motion_path, 0, 0);
        FUN_00057b58(self->model, 0.0f, 0, 0);
        SetSpeed(self->model, 1.0f);
        SetLoop(self->model, 1);
        KeepSpeed(self->model);
        FUN_0001cb88(DAT_0030ebf4);
    }
}
