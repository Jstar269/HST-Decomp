/* HSTMATCH module=EBOOT.BIN start=0x00293698 end=0x00293758 symbol=FUN_00293698 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the matrix and model of hst/court_actor.h; exact match verified; names and types await human review. */
#include "hst/court_actor.h"

struct ModelHolder {
    char pad00[0x78];
    ActorModel *model;      /* 0x78 */
};

extern "C" void FUN_00055044(ActorModel *, const Mat4 *);

/* Moves the model to a position, its orientation kept. */
extern "C" void FUN_00293698(ModelHolder *self, const Vec4 *pos)
{
    ActorModel *model = self->model;
    Mat4 place = model->place;
    place.r3 = *pos;
    FUN_00055044(model, &place);
}
