/* HSTMATCH module=hstp_trans_main.prx start=0x002a4ca4 end=0x002a4d64 symbol=FUN_002a4ca4 lang=c++ */
/* Clone of src/eboot/mat4_row_replace_store_00293698.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the matrix and model of hst/court_actor.h; exact match verified; names and types await human review. */
#include "hst/court_actor.h"

struct ModelHolder {
    char pad00[0x78];
    ActorModel *model;      /* 0x78 */
};

extern "C" void FUN_00055b64(ActorModel *, const Mat4 *);

/* Moves the model to a position, its orientation kept. */
extern "C" void FUN_002a4ca4(ModelHolder *self, const Vec4 *pos)
{
    ActorModel *model = self->model;
    Mat4 place = model->place;
    place.r3 = *pos;
    FUN_00055b64(model, &place);
}
