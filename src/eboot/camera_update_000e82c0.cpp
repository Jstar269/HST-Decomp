/* HSTMATCH module=EBOOT.BIN start=0x000e82c0 end=0x000e8458 symbol=FUN_000e82c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (restructured from the near miss wip/draft_000e82c0.c); corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the matrix as four vectors with its last row replaced, and the lights with temporary vectors; exact match verified; names and types await human review. */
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
extern View *DAT_003313c4;
void FUN_00055044(void *, const Mat4 *);
void FUN_00055798(void *, Lens *);
void FUN_0005ba78(Lens *, View *);
void FUN_0005c76c(Lens *, float, float, float, float);
void FUN_0005c854(Lens *, int, const Vec4 *, const Vec4 *);
void FUN_0005cbac(Lens *, float *, float *, float *, float *);
}

static inline void SetLight(Lens *lens, int no, const Vec4 &direction, const Vec4 &color)
{
    FUN_0005c854(lens, no, &direction, &color);
}

/* Gives the model a light from the front and one from behind in its own colour, and draws it with the matrix at the
   object's place. */
extern "C" void FUN_000e82c0(Obj *self, const Mat4 *src)
{
    float t1, t2, t3, t4;               /* read, not used */
    Mat4 m;
    m = *src;
    FUN_0005ba78(&self->lens, DAT_003313c4);
    FUN_0005cbac(&self->lens, &t1, &t2, &t3, &t4);
    FUN_0005c76c(&self->lens, self->color.x, self->color.y, self->color.z, self->alpha * self->fade);
    SetLight(&self->lens, 0, Vec4(0.0f, 0.0f, -1.0f, 0.0f), self->color);
    SetLight(&self->lens, 1, Vec4(0.0f, 0.0f, 1.0f, 0.0f), self->color);
    Mat4 world = m;
    world.r[3].x = self->place.x;
    world.r[3].y = self->place.y;
    world.r[3].z = self->place.z;
    world.r[3].w = self->place.w;
    FUN_00055044(self->model, &world);
    FUN_00055798(self->model, &self->lens);
}
