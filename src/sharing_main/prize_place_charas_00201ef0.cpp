/* HSTMATCH module=hstp_trans_main.prx start=0x00201ef0 end=0x002025e0 symbol=FUN_00201ef0 lang=c++ helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of prize_place_charas_001f3a30.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4(const Mat4 &o)
    {
        r0.x = o.r0.x; r0.y = o.r0.y; r0.z = o.r0.z; r0.w = o.r0.w;
        r1.x = o.r1.x; r1.y = o.r1.y; r1.z = o.r1.z; r1.w = o.r1.w;
        r2.x = o.r2.x; r2.y = o.r2.y; r2.z = o.r2.z; r2.w = o.r2.w;
        r3.x = o.r3.x; r3.y = o.r3.y; r3.z = o.r3.z; r3.w = o.r3.w;
    }
};

struct Anim {
    char pad00[0xc0];
    u8 unkc0;              /* 0xc0 */
    char padc1[3];
    float speed;           /* 0xc4 */
    char padc8[8];
    float lastSpeed;       /* 0xd0 */
};

struct Model;
struct MotionSet;
struct Mover;
struct Player;
struct Prize;

extern "C" {
extern const Mat4 DAT_002cc260;         /* identity */
extern const int DAT_002d92c4[];
extern const char DAT_003963d4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00396884[];   /* "0 <= result && result < 6" */
extern const char DAT_003968c8[];   /* "pCamera" */
extern const char DAT_00396428[];   /* "prize.cpp" */
static void FUN_001fbc18(...) {}
extern const float DAT_003968c4;
extern void *DAT_003e19f0;
extern u8 DAT_003eaaf0;
Player *FUN_00089f84(void *);
const Vec4 *FUN_0009575c(void *);
void FUN_00095358(Model *, const Mat4 *);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_00201ca4(Prize *, Model *, MotionSet *, int, int, int);
void FUN_00055b64(Anim *, Mat4 *);
void FUN_00049380(Mover *, float, int, int);
void FUN_00059ac0(Anim *, int, int);
void FUN_00059ba8(float, Anim *, int);
void FUN_00059c1c(Anim *, int, float);
void FUN_0005ff00(Anim *, float);
void FUN_00059d68(Anim *, int);
}

/* The object that carries the camera or the character through the scene. */
struct Mover {
    Anim *anim;

    void SetMode(int mode)
    {
        Anim *a = anim;
        FUN_00059ac0(a, mode, -1);
        a->unkc0 = mode;
    }
    void SetSpeed(float speed)
    {
        Anim *a = anim;
        FUN_00059ba8(speed, a, -1);
        a->speed = speed;
    }
    void SetTime(float time)
    {
        Anim *a = anim;
        FUN_00059c1c(a, -1, time);
        FUN_0005ff00(a, time);
    }
    void Commit()
    {
        Anim *a = anim;
        FUN_00059d68(a, -1);
        a->lastSpeed = a->speed;
    }
};

struct Kind {
    char pad00[8];
    Mover *mover;          /* 0x08 */
};

struct MotionSet {
    Kind own[10];          /* 0x00 */
    Kind partner[10];      /* 0x78 */
};

struct Model {
    virtual void v0();
    virtual void Update();
};

struct Player {
    char pad000[0x5bc];
    void *model;           /* 0x5bc */
};

struct Stage {
    char pad00[0xe8];
    u8 far;                /* 0xe8 */
    u8 pair;               /* 0xe9 */
};

struct Target {
    char pad00[0x10];
    Vec4 pos;              /* 0x10 */
};

struct Prize {
    char pad0000[0x3a0];
    Model *model[4];       /* 0x3a0 */
    MotionSet *motion[4];  /* 0x3b0 */
    Mover *mover;          /* 0x3c0 */
    char pad03c4[0x3d0 - 0x3c4];
    int partner;           /* 0x3d0 */
    char pad03d4[0x521 - 0x3d4];
    u8 unk521;             /* 0x521 */
    char pad0522[2];
    int scene;             /* 0x524 */
    char pad0528[0x564 - 0x528];
    Target *target;        /* 0x564 */
    char pad0568[0x570 - 0x568];
    Vec4 pos;              /* 0x570 */
    char pad0580[4];
    Stage *stage;          /* 0x584 */
};

/* Motion of a result, checked against the table. */
static inline int MotionKind(int result)
{
    if (!(0 <= result && result < 6)) {
        FUN_001fbc18(DAT_003963d4, DAT_00396884, DAT_00396428, 728);
        for (;;) {}
    }
    return DAT_002d92c4[result];
}

/* Puts the characters of the result scene in their places, on the winner's side of the court. */
extern "C" void FUN_00201ef0(Prize *self)
{
    int kind = MotionKind(self->scene);
    Player *player = FUN_00089f84(DAT_003e19f0);
    float side = 1.0f;
    float angle = 0.0f;
    float shift = -0.8f;
    if (player) {
        side = FUN_0009575c(player->model)->z < 0.0f ? -1 : 1;
        if (FUN_0009575c(player->model)->z < 0.0f) {
            angle = 3.1415927f;
            self->stage->far = 0;
        } else {
            shift *= -1.0f;
            self->stage->far = 1;
        }
    }
    Mat4 m = DAT_002cc260;
    FUN_0004d644(&m, &m, angle);
    m.r3.z += DAT_003968c4 * side;
    m.r0.Set(-m.r0.x, -m.r0.y, -m.r0.z, -m.r0.w);
    m.r2.Set(-m.r2.x, -m.r2.y, -m.r2.z, -m.r2.w);
    self->mover = 0;
    if (DAT_003eaaf0 == 1) {
        self->stage->pair = 1;
        Mat4 left = m;
        Mat4 right = m;
        left.r3.x += shift;
        right.r3.x -= shift;
        for (int i = 0; i < 4; i++) {
            if (self->model[i]) {
                if (self->unk521) {
                    if (i == self->partner) {
                        FUN_00095358(self->model[i], &left);
                        self->model[i]->Update();
                        FUN_00201ca4(self, self->model[i], self->motion[i], i, 0, 0);
                    } else {
                        FUN_00095358(self->model[i], &right);
                        self->model[i]->Update();
                        FUN_00201ca4(self, self->model[i], self->motion[i], i, 1, 0);
                    }
                } else {
                    if (i == self->partner)
                        FUN_00095358(self->model[i], &left);
                    else
                        FUN_00095358(self->model[i], &right);
                    self->model[i]->Update();
                    FUN_00201ca4(self, self->model[i], self->motion[i], i, kind, 0);
                }
                if (!self->mover)
                    self->mover = self->motion[i]->partner[MotionKind(self->scene)].mover;
            }
        }
    } else {
        self->stage->pair = 0;
        for (int i = 0; i < 4; i++) {
            if (self->model[i]) {
                FUN_00095358(self->model[i], &m);
                self->model[i]->Update();
                FUN_00201ca4(self, self->model[i], self->motion[i], i, kind, 0);
                if (!self->mover)
                    self->mover = self->motion[i]->own[MotionKind(self->scene)].mover;
            }
        }
    }
    Mover *mover = self->mover;
    if (!mover) {
        FUN_001fbc18(DAT_003963d4, DAT_003968c8, DAT_00396428, 4674);
        for (;;) {}
    }
    FUN_00055b64(mover->anim, &m);
    FUN_00049380(mover, 65534.0f, 0, 1);
    mover->SetMode(0);
    mover->SetSpeed(1.0f);
    mover->SetTime(0.0f);
    mover->Commit();
    if (self->target)
        self->target->pos = m.r3;
    self->pos = m.r3;
}
