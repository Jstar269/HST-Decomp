/* HSTMATCH module=EBOOT.BIN start=0x001a9140 end=0x001a96b0 symbol=FUN_001a9140 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));
struct GlobalObj { char pad[512]; float fov, nearZ, farZ; char pad20c[8]; float tangent; };
struct O { char pad[16]; Vec4 camera, point0, point1; };
struct Config {
    float get(char *key);
    Vec4 read(char *x, char *y, char *z, float w);
};
extern "C" {
extern GlobalObj *DAT_003313c4;
extern char DAT_002e1d24[], DAT_002e1d34[], DAT_002e1d44[], DAT_002e1d58[], DAT_002e1d6c[], DAT_002e1d80[], DAT_002e1d94[], DAT_002e1da8[], DAT_002e1dbc[];
extern char DAT_002e1dc8[], DAT_002e1ddc[], DAT_002e1df0[], DAT_002e1e04[], DAT_002e1e18[], DAT_002e1e2c[], DAT_002e1e40[], DAT_002e1e50[], DAT_002e1e60[], DAT_002e1e70[], DAT_002e1e88[], DAT_002e1ea0[], DAT_002e1eb8[], DAT_002e1ed0[], DAT_002e1ee8[], DAT_002e1f00[];
Config *FUN_001ff670();
float FUN_000657e4(Config *, char *, int);
float FUN_0000c000(float);
void FUN_0005c810(GlobalObj *, int, const Vec4 *);
Vec4 FUN_00022518(const Vec4 &);
void FUN_0005c7a4(GlobalObj *, int, Vec4 *);
void FUN_0005c76c(GlobalObj *, float, float, float, float);
int FUN_00065740(Config *, const char *, int);
void FUN_0005c900(GlobalObj *, int);
void FUN_0005c954(GlobalObj *, int, const Vec4 *);
void FUN_0005c998(GlobalObj *, int, const Vec4 *);
void FUN_0005bbd4(GlobalObj *, float, float, float, float, float, float);
}

inline float Config::get(char *key) { return FUN_000657e4(this, key, 1); }
inline Vec4 Config::read(char *x, char *y, char *z, float w)
{
    return Vec4(get(x), get(y), get(z), w);
}
inline Vec4 normalized(const Vec4 &v)
{
    Vec4 n = FUN_00022518(v);
    n.w = 0.0f;
    return n;
}
inline void setFov(GlobalObj *g, float f)
{
    g->fov = f;
    g->tangent = FUN_0000c000(0.008726646f * f);
}
extern "C" void FUN_001a9140(O *self, void *)
{
    Config *c = FUN_001ff670();
    float z = c->get(DAT_002e1d24);
    self->camera = Vec4(0, c->get(DAT_002e1d34), z, 0);
    Vec4 dir0 = c->read(DAT_002e1d6c, DAT_002e1d58, DAT_002e1d44, 0);
    Vec4 dir1 = c->read(DAT_002e1da8, DAT_002e1d94, DAT_002e1d80, 0);
    DAT_003313c4->nearZ = c->get(DAT_002e1d24) - 4.0f;
    DAT_003313c4->farZ = 4.0f + c->get(DAT_002e1d24);
    float fov = c->get(DAT_002e1dbc);
    setFov(DAT_003313c4, fov);
    if (dir0.x == 0.0f && dir0.y == 0.0f && dir0.z == 0.0f) {
        Vec4 black(0, 0, 0, 0);
        FUN_0005c810(DAT_003313c4, 0, &black);
    } else {
        normalized(dir0);
        FUN_0005c7a4(DAT_003313c4, 0, &dir0);
        Vec4 color = c->read(DAT_002e1df0, DAT_002e1ddc, DAT_002e1dc8, 0);
        FUN_0005c810(DAT_003313c4, 0, &color);
    }
    if (dir1.x == 0.0f && dir1.y == 0.0f && dir1.z == 0.0f) {
        Vec4 black(0, 0, 0, 0);
        FUN_0005c810(DAT_003313c4, 1, &black);
    } else {
        normalized(dir1);
        FUN_0005c7a4(DAT_003313c4, 1, &dir1);
        Vec4 color = c->read(DAT_002e1e2c, DAT_002e1e18, DAT_002e1e04, 0);
        FUN_0005c810(DAT_003313c4, 1, &color);
    }
    float r = c->get(DAT_002e1e40);
    float g = c->get(DAT_002e1e50);
    float b = c->get(DAT_002e1e60);
    FUN_0005c76c(DAT_003313c4, r, g, b, 1);
    if (FUN_00065740(c, DAT_002e1e70, 1)) {
        FUN_0005c900(DAT_003313c4, 1);
        Vec4 pos(0, c->get(DAT_002e1d34), 0, 1);
        FUN_0005c954(DAT_003313c4, 0, &pos);
        self->point0 = c->read(DAT_002e1eb8, DAT_002e1ea0, DAT_002e1e88, 1);
        self->point1 = c->read(DAT_002e1f00, DAT_002e1ee8, DAT_002e1ed0, 1);
        FUN_0005c998(DAT_003313c4, 0, &self->point0);
    }
    FUN_0005bbd4(DAT_003313c4, 0, 0, 480, 272, 240, 136);
}
