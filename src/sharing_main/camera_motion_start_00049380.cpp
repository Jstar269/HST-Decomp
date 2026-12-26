/* HSTMATCH module=hstp_trans_main.prx start=0x00049380 end=0x000495f8 symbol=FUN_00049380 lang=c++ */
/* Clone of src/eboot/camera_motion_start_000494d0.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Starts a camera motion and looks up the nodes of the numbered camera by name, two spellings for each; fails when
   a node is missing. */
#pragma inline_depth(8)
struct Fade {
    char pad0[0xc];
    float duration; /* 0x0c */
    char pad10[0x52 - 0x10];
    bool active; /* 0x52 */
    void Stop() { duration = 0.0f; active = false; }
};
struct Model {
    char pad0[8];
    void *nodes; /* 0x08 */
};
struct Animation {
    int clip; /* 0x00 */
};
struct Motion {
    char pad0[0x8c];
    Model *model; /* 0x8c */
    char pad90[0xf4 - 0x90];
    Animation *animation; /* 0xf4 */
    int Clip() const { return animation ? animation->clip : 0; }
};
extern "C" {
/* names of the nodes, with room for the number of the camera */
extern const char *const DAT_00375f48[];
extern const char DAT_00375f84[]; /* "Invalid camera node name.\n" */
extern Fade *DAT_003daec4;
extern Fade *DAT_003daec8;
int FUN_000143b0(char *to, const char *format, ...); /* sprintf */
int FUN_0002fea8(void *nodes, const char *name);
void FUN_000495f8(...); /* empty debug print */
void FUN_000587ac(Motion *self, int layer, int clip, float time);
void FUN_00059ca4(Motion *self, int layer);
}
struct CameraMotion {
    Motion *motion; /* 0x00 */
    char pad4[4];
    int number;     /* 0x08 */
    int eye;        /* 0x0c: node numbers */
    int target;     /* 0x10 */
    int up;         /* 0x14 */
    int fade_in;    /* 0x18 */
    int fade_out;   /* 0x1c */
    float fade_time; /* 0x20 */
    int Find(const char *name) const { return motion->model->nodes ? FUN_0002fea8(motion->model->nodes, name) : -1; }
};

extern "C" bool FUN_00049380(CameraMotion *self, int clip, int number, float fade_time)
{
    self->number = -1;
    self->eye = -1;
    self->target = -1;
    self->up = -1;
    self->fade_in = -1;
    self->fade_out = -1;
    self->fade_time = 65534.0f;
    if (clip < 0) {
        DAT_003daec4->Stop();
        DAT_003daec8->Stop();
    }
    if (self->motion->model) {
        FUN_000587ac(self->motion, 0, clip, 0.0f);
        if (self->motion->Clip()) {
            char name[64];
            for (int i = 0; i < 2; i++) {
                FUN_000143b0(name, DAT_00375f48[i], number);
                self->eye = self->Find(name);
                if (self->eye >= 0)
                    break;
            }
            for (int i = 0; i < 2; i++) {
                FUN_000143b0(name, DAT_00375f48[i + 2], number);
                self->target = self->Find(name);
                if (self->target >= 0)
                    break;
            }
            for (int i = 0; i < 2; i++) {
                FUN_000143b0(name, DAT_00375f48[i + 4], number);
                self->up = self->Find(name);
                if (self->up >= 0)
                    break;
            }
            if (self->eye >= 0 && self->target >= 0 && self->up >= 0) {
                self->number = number;
                FUN_000143b0(name, DAT_00375f48[9], number);
                self->fade_in = self->Find(name);
                FUN_000143b0(name, DAT_00375f48[14], number);
                self->fade_out = self->Find(name);
            } else {
                FUN_000495f8(DAT_00375f84);
            }
            self->fade_time = fade_time;
            FUN_00059ca4(self->motion, -1);
        }
    }
    return self->number >= 0;
}
