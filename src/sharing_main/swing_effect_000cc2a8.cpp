/* HSTMATCH module=hstp_trans_main.prx start=0x000cc2a8 end=0x000cc50c symbol=FUN_000cc2a8 lang=c++ */
/* Clone of src/eboot/swing_effect_000c8708.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes w3f3 and terraflex); exact match verified; names and types await human review. */
/* Plays the swing effect of one player: at the marked bone, moved a little away from the player towards the ball. */
#pragma inline_depth(8)
struct Vec4;
extern "C" {
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224c0(Vec4 *out, const Vec4 *a, float scale);
void FUN_00022540(Vec4 *out, const Vec4 *a);
}
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator+(const Vec4 &b) const { Vec4 r; FUN_00022440(&r, this, &b); return r; }
    Vec4 operator-(const Vec4 &b) const { Vec4 r; FUN_0002245c(&r, this, &b); return r; }
    Vec4 operator-() const { Vec4 r; r.x = -x; r.y = -y; r.z = -z; r.w = -w; return r; }
    Vec4 operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
    Vec4 Normalized() const { Vec4 r; FUN_00022540(&r, this); r.w = 0.0f; return r; }
    void SetDifference(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); *this = r; }
    void TurnBack() { *this = -Normalized(); }
};
struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
    const Vec4 &Position() const { return r3; }
};
struct Model {
    char pad00[0x30];
    Mat4 matrix;            /* 0x30 */
};
struct Ball {
    char pad00[0x10];
    Vec4 position;          /* 0x10 */
};
struct Body {
    char pad00[0x58];
    Model *model;           /* 0x58 */
};
struct Player {
    char pad000[0x5bc];
    Body *body;             /* 0x5bc */
};
struct EffectSet {
    char pad00[0x44];
    int handle;             /* 0x44 */
};
struct Game {
    char pad00[0x70];
    Player *player[6];      /* 0x70 */
    Ball *ball;             /* 0x88 */
    char pad8c[4];
    EffectSet *effects;     /* 0x90 */
};
struct BoneMark {
    int bone;               /* 0x00 */
    char pad04[0x20];
};
struct SwingEffect {
    char pad00[0xd8];
    BoneMark mark[2];       /* 0xd8 */
};
extern Mat4 DAT_002cc260;
extern Game *DAT_003e19f0;
extern "C" {
Mat4 FUN_00055d60(Model *model, int bone);
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224c0(Vec4 *out, const Vec4 *a, float scale);
void FUN_00022540(Vec4 *out, const Vec4 *a);
void FUN_000d2350(int handle, const Mat4 *place, int kind, int flag, float life, float scale, float delay);
}
extern "C" void FUN_000cc2a8(SwingEffect *self, int player)
{
    Model *model = DAT_003e19f0->player[player]->body->model;
    Mat4 place = DAT_002cc260;
    Vec4 dir;
    Vec4 ball = DAT_003e19f0->ball->position;
    dir.SetDifference(model->matrix.r3, ball);
    dir.y = 0.0f;
    dir.TurnBack();
    place.r3 = dir * 0.14999999f + FUN_00055d60(model, self->mark[player].bone).r3;
    FUN_000d2350(DAT_003e19f0->effects->handle, &place, 0, 1, 3500.0f, 1.0f, 0.0f);
}
