/* HSTMATCH module=EBOOT.BIN start=0x00097110 end=0x00097520 symbol=FUN_00097110 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Draws the player's portrait once: poses the model at the origin, renders it off screen, cuts a disc out of the
   picture into the portrait texture (the alpha bit comes from the mask buffer) and restores the old pose. */

#define PORTRAIT_X 208
#define PORTRAIT_Y 104
#define PORTRAIT_SIZE 64
#define PORTRAIT_RADIUS 32
#define SCREEN_PITCH 512
#define MASK_BUFFER_OFFSET 0x288000
#define TRACK_COUNT 2
#define MOTION_IDLE 0xe2

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Track {
    int motion;             /* 0x00 */
    int unk4;
    unsigned char loop;     /* 0x08 */
    char pad9[0x10 - 9];
    float speed;            /* 0x10 */
    float time;             /* 0x14 */
    char pad18[0x34 - 0x18];
};

struct Body {
    char pad00[0xf0];
    Track track[TRACK_COUNT];   /* 0xf0 */
};

struct Face;

struct Model {
    virtual void s0();
    virtual void Update();
    char pad04[0x50 - 4];
    Face *face;             /* 0x50 */
    int unk54;
    Body *body;             /* 0x58 */
    int Motion(int i) const { return body ? body->track[i].motion : -1; }
    unsigned char Loop(int i) const { return body ? body->track[i].loop : 0; }
    float Time(int i) const { return body ? body->track[i].time : 0.0f; }
    float Speed(int i) const { return body ? body->track[i].speed : 1.0f; }
};

struct Texture;
struct TextureRef {
    int unk0;
    int id;
};

struct PortraitPlayer {
    char pad000[0x5bc];
    Model *model;           /* 0x5bc */
    char pad5c0[0x784 - 0x5c0];
    unsigned char wanted;   /* 0x784 */
    char pad785[3];
    TextureRef texture;     /* 0x788 */
};

/* 16-bit pixel; the last bit is the alpha bit. */
struct Pixel {
    unsigned char low;
    unsigned char high : 7;
    unsigned char alpha : 1;
};

struct Node;

extern "C" {
extern const Mat4 DAT_002bc410;         /* identity */
extern Node DAT_0030fe20;
extern unsigned char DAT_00338711;
void FUN_00092e38(Model *);
void FUN_00092e1c(Model *);
const Mat4 *FUN_00093818(Model *);
void FUN_00091dd8(Model *, int, unsigned char, float, int, unsigned char, float);
void FUN_00093434(Model *, const Mat4 *);
void FUN_000937a0(Model *, float, int);
void FUN_000478d4(int, int);
void FUN_00096e18(Node *, int);
void FUN_0001f20c(PortraitPlayer *, int, unsigned char);
void *FUN_00010184(int, int);
void FUN_000104e0(void *);
void FUN_0005f030(Face *, float, int);
void FUN_0005f110(Face *, float);
void FUN_000483d0(void *, int, int, int, int);
int FUN_002b7a50();
unsigned short *FUN_00051450(TextureRef *);
void FUN_000b270c(PortraitPlayer *, int, unsigned char, float, int, unsigned char, float, unsigned char, int, int, float);
}

extern "C" void FUN_00097110(PortraitPlayer *self)
{
    if (!self->wanted)
        return;
    self->wanted = 0;
    FUN_00092e38(self->model);
    int motion[TRACK_COUNT];
    unsigned char loop[TRACK_COUNT];
    float time[TRACK_COUNT];
    float speed[TRACK_COUNT];
    Mat4 place = *FUN_00093818(self->model);
    for (int i = 0; i < TRACK_COUNT; i++) {
        motion[i] = self->model->Motion(i);
        loop[i] = self->model->Loop(i);
        time[i] = self->model->Time(i);
        speed[i] = self->model->Speed(i);
    }
    FUN_00091dd8(self->model, 0, 0, 0.0f, 0, 0, 0.0f);
    FUN_00091dd8(self->model, -1, 0, 0.0f, -1, 0, 0.0f);
    FUN_00093434(self->model, &DAT_002bc410);
    self->model->Update();
    FUN_000478d4(0, 0);
    FUN_00096e18(&DAT_0030fe20, 0);
    FUN_0001f20c(self, 2, 1);
    unsigned short *picture = (unsigned short *)FUN_00010184(16, PORTRAIT_SIZE * PORTRAIT_SIZE * 2);
    DAT_00338711 = 1;
    FUN_0005f030(self->model->face, 0.0f, MOTION_IDLE);
    FUN_0005f110(self->model->face, 0.0f);
    FUN_000483d0(picture, PORTRAIT_X, PORTRAIT_Y, PORTRAIT_SIZE, PORTRAIT_SIZE);
    unsigned short *mask = (unsigned short *)(FUN_002b7a50() + MASK_BUFFER_OFFSET);
    unsigned short *in = picture;
    unsigned short *out = FUN_00051450(&self->texture);
    mask += PORTRAIT_Y * SCREEN_PITCH + PORTRAIT_X;
    for (int y = 0; y < PORTRAIT_SIZE; y++) {
        for (int x = 0; x < PORTRAIT_SIZE; x++) {
            int dx = x - PORTRAIT_RADIUS;
            if (dx >= 0)
                dx++;
            int dy = y - PORTRAIT_RADIUS;
            if (dy >= 0)
                dy++;
            if (dx * dx + dy * dy <= PORTRAIT_RADIUS * PORTRAIT_RADIUS) {
                *out = *in;
                if (*mask)
                    ((Pixel *)out)->alpha = 1;
                else
                    ((Pixel *)out)->alpha = 0;
            } else {
                *out = 0;
            }
            in++;
            out++;
            mask++;
        }
        mask += SCREEN_PITCH - PORTRAIT_SIZE;
    }
    DAT_00338711 = 0;
    if (picture)
        FUN_000104e0(picture);
    FUN_00096e18(&DAT_0030fe20, 1);
    FUN_000478d4(1, 0);
    FUN_00092e1c(self->model);
    FUN_00093434(self->model, &place);
    for (int i = 0; i < TRACK_COUNT; i++)
        FUN_000937a0(self->model, i, speed[i]);
    FUN_000b270c(self, motion[0], loop[0], time[0], motion[1], loop[1], time[1], 0, 0, 0, 0.0f);
    self->model->Update();
}
