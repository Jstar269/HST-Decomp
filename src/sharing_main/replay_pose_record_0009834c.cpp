/* HSTMATCH module=hstp_trans_main.prx start=0x0009834c end=0x00098564 symbol=FUN_0009834c lang=c++ */
/* Clone of src/eboot/replay_pose_record_00096214.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane ds1); exact match verified; names and types await human review. */
/* Records the pose of this player for the replay: frame, motion, turn and position, and the face, side and hand
   states packed into bit fields. */
#pragma inline_depth(8)
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct Matrix {
    Vec4 right, up, forward, position;
};
struct Replay;
struct Pose {
    char pad0[0x20];
    Vec4 turn;     /* 0x20 */
    Vec4 position; /* 0x30 */
    short motion;  /* 0x40 */
    signed char face : 3; /* 0x42 */
    signed char eyes : 5;
    signed char side : 2; /* 0x43 */
    signed char flag0 : 1;
    signed char flag1 : 1;
    signed char flag2 : 1;
    signed char hand : 3;
    float time;    /* 0x44 */
    int frame;     /* 0x48 */
    int number;    /* 0x4c */
    void Set(const Vec4 &new_turn, const Vec4 &new_position, int new_frame, int new_motion, int new_face, int new_eyes, unsigned char new_side,
             bool new_flag0, bool new_flag1, bool new_flag2, int new_hand, float new_time)
    {
        turn = new_turn;
        position = new_position;
        motion = new_motion;
        face = new_face;
        eyes = new_eyes;
        side = new_side;
        flag0 = new_flag0;
        flag1 = new_flag1;
        flag2 = new_flag2;
        hand = new_hand;
        time = new_time;
        frame = new_frame;
    }
};
struct Game {
    char pad0[0x64];
    int frame; /* 0x64 */
};
struct Recorder {
    char pad0[0x780];
    int number; /* 0x780 */
};
extern "C" bool DAT_003e19f8;
struct Player {
    char pad0[0x148];
    int index; /* 0x148 */
    char pad14c[0x1b4 - 0x14c];
    bool hidden; /* 0x1b4 */
    char pad1b5[0x41c - 0x1b5];
    int motion; /* 0x41c */
    char pad420[0x43c - 0x420];
    float time; /* 0x43c */
    char pad440[0x4cf - 0x440];
    unsigned char side; /* 0x4cf */
    char pad4d0[0x4d8 - 0x4d0];
    bool flag0; /* 0x4d8 */
    bool flag1; /* 0x4d9 */
    bool flag2; /* 0x4da */
    char pad4db;
    int hand; /* 0x4dc */
    char pad4e0[4];
    int face; /* 0x4e4 */
    int eyes; /* 0x4e8 */
    char pad4ec[0x550 - 0x4ec];
    Matrix matrix; /* 0x550 */
    bool IsRecorded() const { return DAT_003e19f8 && !hidden; }
};
extern "C" {
extern bool DAT_003e19f8;
extern Game *DAT_003e19f0;
extern Recorder *DAT_003e1e30;
Vec4 FUN_0001cff8(const Matrix &matrix); /* quaternion of a matrix */
Pose *FUN_000c8538(Recorder *self, int index);
}

extern "C" void FUN_0009834c(Player *self)
{
    if (self->IsRecorded()) {
        if (DAT_003e1e30) {
            Pose *pose = FUN_000c8538(DAT_003e1e30, self->index);
            pose->number = DAT_003e1e30->number;
            pose->Set(FUN_0001cff8(self->matrix), self->matrix.position, DAT_003e19f0->frame, self->motion, self->face, self->eyes, self->side,
                      self->flag0, self->flag1, self->flag2, self->hand, self->time);
        }
    }
}
