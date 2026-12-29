/* HSTMATCH module=hstp_trans_main.prx start=0x002b04e4 end=0x002b07a4 symbol=FUN_002b04e4 lang=c++ */
/* Clone of src/eboot/anim_ready_check_002a10d8.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the model is the ActorModel of hst/court_actor.h, whose last track is read through its getter, no volatile; exact match verified; names and types await human review. */
#include "hst/court_actor.h"

/* A model with the state of the actor that plays it. */
struct AnimActor {
    ActorModel model;
    int state;              /* 0x1b0 */
};
extern "C" int FUN_000588b4(AnimActor *, int);

static inline float Length(Track *track)
{
    return track->motion != 0 ? (*track->motion)->length : 0.0f;
}

/* Whether a track has played its motion to the end; a negative number asks for all of them. */
static inline bool IsDone(ActorModel *model, int number)
{
    if (number < 0) {
        for (int i = model->firstTrack; i <= model->LastTrack(); i++) {
            if (model->track[i].frame < Length(&model->track[i]))
                return false;
        }
        return true;
    }
    return model->track[number].frame >= Length(&model->track[number]);
}

/* Whether a track is near its end; track 0 has the shorter margin. */
static inline bool IsNearEnd(ActorModel *model, int number)
{
    float frame = model->track[number].frame;
    float length = Length(&model->track[number]);
    float margin = number == 0 ? 3.0f : 10.0f;
    return frame >= (length - margin) - 1.5f;
}

extern "C" bool FUN_002b04e4(AnimActor *self, int track)
{
    if (track == 0) {
        return IsDone(&self->model, track) && !FUN_000588b4(self, track);
    } else if (self->state == 0 || self->state == 3) {
        return IsNearEnd(&self->model, track);
    } else {
        return IsDone(&self->model, track) && !FUN_000588b4(self, track);
    }
}
