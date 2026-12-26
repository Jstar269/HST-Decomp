/* HSTMATCH module=hstp_trans_main.prx start=0x0009dea8 end=0x0009e040 symbol=FUN_0009dea8 lang=c++ */
/* Reconstruction by an AI agent: port of face_blend_update_0009ba58.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

struct Motion {
    char pad00[0xf0];
    int id;                     /* 0xf0 */
    char padf4[0x104 - 0xf4];
    float time;                 /* 0x104 */
};

struct Model {
    char pad00[0x58];
    Motion *motion;             /* 0x58 */
    int MotionId() const { return motion ? motion->id : -1; }
    float MotionTime() const { return motion ? motion->time : 0.0f; }
};

struct Ball {
    char pad00[0x10];
    Vec4 pos;                   /* 0x10 */
    char pad20[0x1d4 - 0x20];
    int bounces;                /* 0x1d4 */
};

struct Game {
    char pad00[0x3c];
    int state;                  /* 0x3c */
    char pad40[0x88 - 0x40];
    Ball *ball;                 /* 0x88 */
};

struct Player {
    char pad000[0x588];
    float z;                    /* 0x588 */
    char pad58c[0x5a8 - 0x58c];
    float side;                 /* 0x5a8 */
    char pad5ac[0x5bc - 0x5ac];
    Model *model;               /* 0x5bc */
};

extern "C" {
extern Game *DAT_003e19f0;
void FUN_00095ba0(Model *, Vec4 *target);
}

/* Chooses where the player looks: at the ball, straight ahead or at nothing. */
extern "C" void FUN_0009dea8(Player *self)
{
    float weight = 1.0f;
    int id = self->model->MotionId();
    if (id >= 68 && id <= 135 && self->model->MotionTime() <= 5.0f) {
        weight = 0.0f;
    } else if ((id >= 136 && id < 158) || (id >= 158 && id <= 247)) {
        weight = 0.0f;
    } else if (!(DAT_003e19f0->state == 4 || DAT_003e19f0->state == 7 || DAT_003e19f0->state == 5) || DAT_003e19f0->ball->bounces > 1 || self->side * DAT_003e19f0->ball->pos.z < self->z - 5.0f) {
        weight = -1.0f;
    }
    if (weight == 1.0f) {
        Vec4 target = DAT_003e19f0->ball->pos;
        FUN_00095ba0(self->model, &target);
    } else {
        Vec4 target(0.0f, 0.0f, 0.0f, weight);
        FUN_00095ba0(self->model, &target);
    }
}
