/* HSTMATCH module=EBOOT.BIN start=0x0005c374 end=0x0005c76c symbol=FUN_0005c374 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; near miss (8 words); names and types await human review. */
/* Frustum clip planes of the camera: four side planes through the near-plane corners (half-width near * tan(fov/2)
   from the FOV in degrees at +0x200, half-height scaled by height/width; symmetric, unlike the projection frustum
   of 0x5bc58), rotated by the view basis and offset by the eye; stored as columns (x, y, z, d of the four planes
   at +0x230..+0x26c), then the near and far planes along the view direction at +0x270..+0x2ac. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
};

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

static inline Vec4 operator-(const Vec4 &v)
{
    return Vec4(-v.x, -v.y, -v.z, -v.w);
}

struct Camera {
    char pad00[0x110];
    Mat4 view;           /* 0x110 */
    char pad150[0x200 - 0x150];
    float fovDeg;        /* 0x200 */
    float lensNear;      /* 0x204 */
    float lensFar;       /* 0x208 */
    char pad20c[0x220 - 0x20c];
    float viewW;         /* 0x220 */
    float viewH;         /* 0x224 */
    char pad228[0x230 - 0x228];
    Vec4 sideX;          /* 0x230 */
    Vec4 sideY;          /* 0x240 */
    Vec4 sideZ;          /* 0x250 */
    Vec4 sideD;          /* 0x260 */
    Vec4 depthX;         /* 0x270 */
    Vec4 depthY;         /* 0x280 */
    Vec4 depthZ;         /* 0x290 */
    Vec4 depthD;         /* 0x2a0 */
};

extern "C" {
float FUN_0000c000(float x);
Vec4 *FUN_000224f8(Vec4 *out, const Vec4 *a, const Vec4 *b);
Vec4 *FUN_00022518(Vec4 *out, const Vec4 *a);
Vec4 *FUN_00022548(Vec4 *out, const Mat4 *m, const Vec4 *v);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
void FUN_0005c374(Camera *cam);
}

extern "C" void FUN_0005c374(Camera *cam)
{
    Vec4 c[4];
    Vec4 p0, p1, p2, p3;
    Vec4 w0, w1, w2, w3;
    Vec4 eye;
    Vec4 fwd;
    Vec4 nb, nc, nd, na;
    Vec4 back;
    float by, bx, bz, nearD, fz, fy, fx;
    float t = FUN_0000c000(0.5f * (0.017453292f * cam->fovDeg));
    float n = cam->lensNear;
    float halfW = n * t;
    float halfH = halfW * (cam->viewH / cam->viewW);
    c[3] = Vec4(-halfW, -halfH, n, 0.0f);
    c[2] = Vec4(-halfW, halfH, n, 0.0f);
    c[1] = Vec4(halfW, -halfH, n, 0.0f);
    c[0] = Vec4(halfW, halfH, n, 0.0f);
    nb = -c[1];
    FUN_000224f8(&p0, &nb, &c[3]);
    nc = -c[2];
    FUN_000224f8(&p1, &nc, &c[0]);
    nd = -c[3];
    FUN_000224f8(&p2, &nd, &c[2]);
    na = -c[0];
    FUN_000224f8(&p3, &na, &c[1]);
    FUN_00022518(&p0, &p0);
    p0.w = 0.0f;
    FUN_00022518(&p1, &p1);
    p1.w = 0.0f;
    FUN_00022518(&p2, &p2);
    p2.w = 0.0f;
    FUN_00022518(&p3, &p3);
    p3.w = 0.0f;
    FUN_00022548(&w0, &cam->view, &p0);
    FUN_00022548(&w1, &cam->view, &p1);
    FUN_00022548(&w2, &cam->view, &p2);
    FUN_00022548(&w3, &cam->view, &p3);
    eye = cam->view.r3;
    w0.w = -FUN_000224d8(&w0, &eye);
    w1.w = -FUN_000224d8(&w1, &eye);
    w2.w = -FUN_000224d8(&w2, &eye);
    w3.w = -FUN_000224d8(&w3, &eye);
    cam->sideX = Vec4(w0.x, w1.x, w2.x, w3.x);
    cam->sideY = Vec4(w0.y, w1.y, w2.y, w3.y);
    cam->sideZ = Vec4(w0.z, w1.z, w2.z, w3.z);
    cam->sideD = Vec4(w0.w, w1.w, w2.w, w3.w);
    fwd = cam->view.r2;
    fx = fwd.x;
    fy = fwd.y;
    fz = fwd.z;
    nearD = -FUN_000224d8(&fwd, &eye) - cam->lensNear;
    bz = -fwd.z;
    by = -fwd.y;
    bx = -fwd.x;
    back = Vec4(bx, by, bz, -fwd.w);
    float farD = cam->lensFar - FUN_000224d8(&back, &eye);
    cam->depthX = Vec4(fx, bx, 0.0f, 0.0f);
    cam->depthY = Vec4(fy, by, 0.0f, 0.0f);
    cam->depthZ = Vec4(fz, bz, 0.0f, 0.0f);
    cam->depthD = Vec4(nearD, farD, 0.0f, 0.0f);
}
// near miss: 8 words left, all in the corner set-up (0x5c40c..0x5c448): retail keeps halfH in $f1 and -halfW in $f2,
// ours swaps them. Tried: halfH declared first / at the top / after the saved-register floats, a separate aspect
// local. Everything else matches: the saved-register floats need the declaration order by, bx, bz, nearD, fz, fy,
// fx; the back vector is negated z, y, x; the negated corners are named locals declared at the top (frame layout).
