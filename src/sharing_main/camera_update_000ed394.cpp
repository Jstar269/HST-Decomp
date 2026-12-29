/* HSTMATCH module=hstp_trans_main.prx start=0x000ed394 end=0x000ed52c symbol=FUN_000ed394 lang=c++ */
/* Clone of src/eboot/camera_update_000e82c0.cpp (hstclone.py tag c071107): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the matrix as four vectors with its last row replaced, and the lights with temporary vectors; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Mat4 {
    Vec4 r[4];
};

/* The copied view with its own lights (fields not named here). */
struct Lens { char pad[4]; };
struct Obj {
    char pad00[0x3c];
    void *model;                        /* 0x03c */
    float alpha;                        /* 0x040 */
    char pad44[0xc];
    Lens lens;                          /* 0x050 */
    char pad54[0x320 - 0x54];
    Vec4 place;                         /* 0x320 */
    char pad330[0x50];
    Vec4 color;                         /* 0x380 */
    float fade;                         /* 0x390 */
};

struct View;
extern "C" {
extern View *DAT_003da704;
void FUN_00055b64(void *, const Mat4 *);
void FUN_00056344(void *, Lens *);
void FUN_0005c700(Lens *, View *);
void FUN_0005d3f4(Lens *, float, float, float, float);
void FUN_0005d580(Lens *, int, const Vec4 *, const Vec4 *);
void FUN_0005d938(Lens *, float *, float *, float *, float *);
}

static inline void SetLight(Lens *lens, int no, const Vec4 &direction, const Vec4 &color)
{
    FUN_0005d580(lens, no, &direction, &color);
}

/* Gives the model a light from the front and one from behind in its own colour, and draws it with the matrix at the
   object's place. */
extern "C" void FUN_000ed394(Obj *self, const Mat4 *src)
{
    float t1, t2, t3, t4;               /* read, not used */
    Mat4 m;
    m = *src;
    FUN_0005c700(&self->lens, DAT_003da704);
    FUN_0005d938(&self->lens, &t1, &t2, &t3, &t4);
    FUN_0005d3f4(&self->lens, self->color.x, self->color.y, self->color.z, self->alpha * self->fade);
    SetLight(&self->lens, 0, Vec4(0.0f, 0.0f, -1.0f, 0.0f), self->color);
    SetLight(&self->lens, 1, Vec4(0.0f, 0.0f, 1.0f, 0.0f), self->color);
    Mat4 world = m;
    world.r[3].x = self->place.x;
    world.r[3].y = self->place.y;
    world.r[3].z = self->place.z;
    world.r[3].w = self->place.w;
    FUN_00055b64(self->model, &world);
    FUN_00056344(self->model, &self->lens);
}
