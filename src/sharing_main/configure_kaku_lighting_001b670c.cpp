/* HSTMATCH module=hstp_trans_main.prx start=0x001b670c end=0x001b6c7c symbol=FUN_001b670c lang=c++ */
/* Clone of src/eboot/configure_kaku_lighting_001a9140.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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
extern GlobalObj *DAT_003da704;
extern char DAT_003895f4[], DAT_00389604[], DAT_00389614[], DAT_00389628[], DAT_0038963c[], DAT_00389650[], DAT_00389664[], DAT_00389678[], DAT_0038968c[];
extern char DAT_00389698[], DAT_003896ac[], DAT_003896c0[], DAT_003896d4[], DAT_003896e8[], DAT_003896fc[], DAT_00389710[], DAT_00389720[], DAT_00389730[], DAT_00389740[], DAT_00389758[], DAT_00389770[], DAT_00389788[], DAT_003897a0[], DAT_003897b8[], DAT_003897d0[];
Config *FUN_0020de40();
float FUN_00066bb0(Config *, char *, int);
float FUN_0000c018(float);
void FUN_0005d4fc(GlobalObj *, int, const Vec4 *);
Vec4 FUN_00022540(const Vec4 &);
void FUN_0005d42c(GlobalObj *, int, Vec4 *);
void FUN_0005d3f4(GlobalObj *, float, float, float, float);
int FUN_00066a84(Config *, const char *, int);
void FUN_0005d68c(GlobalObj *, int);
void FUN_0005d6e0(GlobalObj *, int, const Vec4 *);
void FUN_0005d724(GlobalObj *, int, const Vec4 *);
void FUN_0005c85c(GlobalObj *, float, float, float, float, float, float);
}

inline float Config::get(char *key) { return FUN_00066bb0(this, key, 1); }
inline Vec4 Config::read(char *x, char *y, char *z, float w)
{
    return Vec4(get(x), get(y), get(z), w);
}
inline Vec4 normalized(const Vec4 &v)
{
    Vec4 n = FUN_00022540(v);
    n.w = 0.0f;
    return n;
}
inline void setFov(GlobalObj *g, float f)
{
    g->fov = f;
    g->tangent = FUN_0000c018(0.008726646f * f);
}
extern "C" void FUN_001b670c(O *self, void *)
{
    Config *c = FUN_0020de40();
    float z = c->get(DAT_003895f4);
    self->camera = Vec4(0, c->get(DAT_00389604), z, 0);
    Vec4 dir0 = c->read(DAT_0038963c, DAT_00389628, DAT_00389614, 0);
    Vec4 dir1 = c->read(DAT_00389678, DAT_00389664, DAT_00389650, 0);
    DAT_003da704->nearZ = c->get(DAT_003895f4) - 4.0f;
    DAT_003da704->farZ = 4.0f + c->get(DAT_003895f4);
    float fov = c->get(DAT_0038968c);
    setFov(DAT_003da704, fov);
    if (dir0.x == 0.0f && dir0.y == 0.0f && dir0.z == 0.0f) {
        Vec4 black(0, 0, 0, 0);
        FUN_0005d4fc(DAT_003da704, 0, &black);
    } else {
        normalized(dir0);
        FUN_0005d42c(DAT_003da704, 0, &dir0);
        Vec4 color = c->read(DAT_003896c0, DAT_003896ac, DAT_00389698, 0);
        FUN_0005d4fc(DAT_003da704, 0, &color);
    }
    if (dir1.x == 0.0f && dir1.y == 0.0f && dir1.z == 0.0f) {
        Vec4 black(0, 0, 0, 0);
        FUN_0005d4fc(DAT_003da704, 1, &black);
    } else {
        normalized(dir1);
        FUN_0005d42c(DAT_003da704, 1, &dir1);
        Vec4 color = c->read(DAT_003896fc, DAT_003896e8, DAT_003896d4, 0);
        FUN_0005d4fc(DAT_003da704, 1, &color);
    }
    float r = c->get(DAT_00389710);
    float g = c->get(DAT_00389720);
    float b = c->get(DAT_00389730);
    FUN_0005d3f4(DAT_003da704, r, g, b, 1);
    if (FUN_00066a84(c, DAT_00389740, 1)) {
        FUN_0005d68c(DAT_003da704, 1);
        Vec4 pos(0, c->get(DAT_00389604), 0, 1);
        FUN_0005d6e0(DAT_003da704, 0, &pos);
        self->point0 = c->read(DAT_00389788, DAT_00389770, DAT_00389758, 1);
        self->point1 = c->read(DAT_003897d0, DAT_003897b8, DAT_003897a0, 1);
        FUN_0005d724(DAT_003da704, 0, &self->point0);
    }
    FUN_0005c85c(DAT_003da704, 0, 0, 480, 272, 240, 136);
}
