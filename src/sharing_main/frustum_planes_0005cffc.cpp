/* HSTMATCH module=hstp_trans_main.prx start=0x0005cffc end=0x0005d3f4 symbol=FUN_0005cffc lang=c++ */
/* Clone of src/eboot/frustum_planes_0005c374.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly of the retail function; names and types await human review. */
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
float FUN_0000c018(float x);
Vec4 *FUN_00022520(Vec4 *out, const Vec4 *a, const Vec4 *b);
Vec4 *FUN_00022540(Vec4 *out, const Vec4 *a);
Vec4 *FUN_00022570(Vec4 *out, const Mat4 *m, const Vec4 *v);
float FUN_00022500(const Vec4 *a, const Vec4 *b);
void FUN_0005cffc(Camera *cam);
}

extern "C" void FUN_0005cffc(Camera *cam)
{
    Vec4 c[4];
    Vec4 p0, p1, p2, p3;
    Vec4 w0, w1, w2, w3;
    Vec4 eye;
    Vec4 fwd;
    Vec4 nb, nc, nd, na;
    Vec4 back;
    float by, bx, bz, nearD, fz, fy, fx;
    float t = FUN_0000c018(0.5f * (0.017453292f * cam->fovDeg));
    float n = cam->lensNear;
    float halfW = n * t;
    float ratio = cam->viewH / cam->viewW;
    c[3] = Vec4(-halfW, -(halfW * ratio), n, 0.0f);
    c[2] = Vec4(-halfW, halfW * ratio, n, 0.0f);
    c[1] = Vec4(halfW, -(halfW * ratio), n, 0.0f);
    c[0] = Vec4(halfW, halfW * ratio, n, 0.0f);
    nb = -c[1];
    FUN_00022520(&p0, &nb, &c[3]);
    nc = -c[2];
    FUN_00022520(&p1, &nc, &c[0]);
    nd = -c[3];
    FUN_00022520(&p2, &nd, &c[2]);
    na = -c[0];
    FUN_00022520(&p3, &na, &c[1]);
    FUN_00022540(&p0, &p0);
    p0.w = 0.0f;
    FUN_00022540(&p1, &p1);
    p1.w = 0.0f;
    FUN_00022540(&p2, &p2);
    p2.w = 0.0f;
    FUN_00022540(&p3, &p3);
    p3.w = 0.0f;
    FUN_00022570(&w0, &cam->view, &p0);
    FUN_00022570(&w1, &cam->view, &p1);
    FUN_00022570(&w2, &cam->view, &p2);
    FUN_00022570(&w3, &cam->view, &p3);
    eye = cam->view.r3;
    w0.w = -FUN_00022500(&w0, &eye);
    w1.w = -FUN_00022500(&w1, &eye);
    w2.w = -FUN_00022500(&w2, &eye);
    w3.w = -FUN_00022500(&w3, &eye);
    cam->sideX = Vec4(w0.x, w1.x, w2.x, w3.x);
    cam->sideY = Vec4(w0.y, w1.y, w2.y, w3.y);
    cam->sideZ = Vec4(w0.z, w1.z, w2.z, w3.z);
    cam->sideD = Vec4(w0.w, w1.w, w2.w, w3.w);
    fwd = cam->view.r2;
    fx = fwd.x;
    fy = fwd.y;
    fz = fwd.z;
    nearD = -FUN_00022500(&fwd, &eye) - cam->lensNear;
    bz = -fwd.z;
    by = -fwd.y;
    bx = -fwd.x;
    back = Vec4(bx, by, bz, -fwd.w);
    float farD = cam->lensFar - FUN_00022500(&back, &eye);
    cam->depthX = Vec4(fx, bx, 0.0f, 0.0f);
    cam->depthY = Vec4(fy, by, 0.0f, 0.0f);
    cam->depthZ = Vec4(fz, bz, 0.0f, 0.0f);
    cam->depthD = Vec4(nearD, farD, 0.0f, 0.0f);
}
