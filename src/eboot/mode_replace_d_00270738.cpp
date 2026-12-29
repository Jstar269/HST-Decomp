/* HSTMATCH module=EBOOT.BIN start=0x00270738 end=0x002708ac symbol=FUN_00270738 lang=c++ data=0x002fe330 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): records reached by index, one model class, the file's part name as a string in place; exact match verified; names and types await human review. */
#include "hst/bounce_mark.h"
#include "hst/replace_screen.h"

extern "C" {
extern const char DAT_002fe2b4[]; /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_002fe2d0[]; /* "" */
extern char DAT_0030ebf4[]; /* the loader (hst/loader_obj.h) */
void FUN_0001ca58(void *, const char *, ...);
void FUN_0001cb88(void *);
void *FUN_00000bcc(unsigned);
B_00056b98 *FUN_00094fa4(void *);
unsigned char FUN_00095104(B_00056b98 *, int, int, int, int);
int FUN_002791a4(ReplaceScreen *, int);
int FUN_00279578(ReplaceScreen *, int);
}

/* Replaces the screen's model with the selected one of record table 4. */
extern "C" void FUN_00270738(ReplaceScreen *self)
{
    int index = FUN_002791a4(self, 4);
    index += FUN_00279578(self, 4) * 4;
    if (self->unk180 < 0)
        return;

    const char *part = "racket";
    FUN_0001ca58(DAT_0030ebf4, DAT_002fe2b4, part, part, self->recs4[index].id / 10, DAT_002fe2d0);
    if (self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    B_00056b98 *model = (B_00056b98 *)FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0)
        model = FUN_00094fa4(model);
    self->model = model;
    unsigned char loaded = FUN_00095104(model, 5, self->recs4[index].id / 10, 0, 0);
    if (!loaded && self->model != 0) {
        delete self->model;
        self->model = 0;
    }
    FUN_0001cb88(DAT_0030ebf4);
}
