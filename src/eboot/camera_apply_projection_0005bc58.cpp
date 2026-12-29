/* HSTMATCH module=EBOOT.BIN start=0x0005bc58 end=0x0005c318 symbol=FUN_0005bc58 rodata=0x002bc530 bss=0x003313c8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the clean-up of the matrix rows as one helper that copies row 3 from its source, and read the rows of the identity matrix with one getter each; exact match verified; names and types await human review. */
/* Camera apply: saves last frame's matrices, builds the GE viewport and scissor (clamped to the 480x272 screen limits
   at 0x2d0f78), the off-centre frustum (horizontal extent near * tan(fov/2), vertical extent scaled by height/width),
   the camera matrix (0x4d374) and the view basis, applies an optional mirror (a local static: the identity matrix
   with its first row negated; object in .data at 0x2bc530, guard byte at 0x3313c8), then builds the clip planes
   (0x5c374). Camera layout overlaps include/hst/view_params.h (ViewParams); the two belong in one header at the
   next toolchain migration. */
struct Vec4 {
    float x, y, z, w;
};

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Vec4 GetAxisX() const { return r0; }
    Vec4 GetAxisY() const { return r1; }
    Vec4 GetAxisZ() const { return r2; }
    Vec4 GetPos() const { return r3; }
};

static inline Vec4 operator-(const Vec4 &v)
{
    Vec4 r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    r.w = -v.w;
    return r;
}

extern "C" void FUN_00057344(void *row);
extern "C" void FUN_00054330(void *dst, const Vec4 *src);

/* A matrix row with the math library's out-of-line constructor (0x57344) and copy (0x54330). */
struct LibRow {
    float x, y, z, w;
    LibRow() { FUN_00057344(this); }
    void Set(const Vec4 &v) { FUN_00054330(this, &v); }
};

struct LibMat4 {
    LibRow r0, r1, r2, r3;
    LibMat4(Vec4 a, Vec4 b, Vec4 c, Vec4 d) { r0.Set(a); r1.Set(b); r2.Set(c); r3.Set(d); }
};

/* GE viewport and scissor rectangle of a camera. */
struct CamViewport {
    float offsetX;       /* 0x00 */
    float offsetY;       /* 0x04 */
    float left;          /* 0x08 */
    float right;         /* 0x0c */
    float top;           /* 0x10 */
    float bottom;        /* 0x14 */
    float screenX;       /* 0x18 GE screen offset 2048 - 240 */
    float screenY;       /* 0x1c GE screen offset 2048 - 136 */
};

struct Camera {
    char pad00[0x50];
    float nearZ;         /* 0x50 */
    float farZ;          /* 0x54 */
    float frustLeft;     /* 0x58 */
    float frustRight;    /* 0x5c */
    float frustBottom;   /* 0x60 */
    float frustTop;      /* 0x64 */
    CamViewport vp;      /* 0x68 */
    char pad88[0xd0 - 0x88];
    Mat4 world;          /* 0xd0 camera matrix from eye, at and up */
    Mat4 view;           /* 0x110 view basis */
    Mat4 prevWorld;      /* 0x150 last frame's world */
    Mat4 prevView;       /* 0x190 last frame's view */
    Vec4 eye;            /* 0x1d0 */
    Vec4 at;             /* 0x1e0 */
    Vec4 up;             /* 0x1f0 */
    float fovDeg;        /* 0x200 */
    float lensNear;      /* 0x204 */
    float lensFar;       /* 0x208 */
    int viewX;           /* 0x20c */
    int viewY;           /* 0x210 */
    float tanHalfFov;    /* 0x214 */
    float viewLeft;      /* 0x218 */
    float viewTop;       /* 0x21c */
    float viewW;         /* 0x220 480 for the full screen */
    float viewH;         /* 0x224 272 for the full screen */
    float centerX;       /* 0x228 */
    float centerY;       /* 0x22c */
    char pad230[0x2b0 - 0x230];
    unsigned char mirror; /* 0x2b0 */
};

/* Screen limits of the scissor rectangle: 0, 479, 0, 271. */
extern int DAT_002d0f78;
extern int DAT_002d0f7c;
extern int DAT_002d0f80;
extern int DAT_002d0f84;
extern Mat4 DAT_002bc410; /* identity */

extern "C" {
void FUN_0004d374(Mat4 *out, const Vec4 *eye, const Vec4 *at, const Vec4 *up);
Vec4 *FUN_00022518(Vec4 *out, const Vec4 *a);
Vec4 *FUN_000224f8(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022570(Mat4 *out, const void *a, const Mat4 *b);
Mat4 FUN_00052e18(const Mat4 *a);
void FUN_0005c374(Camera *cam);
void FUN_0005bc58(Camera *cam);
}

static inline float ClampMin(float v, const int &lim)
{
    return (v < lim) ? (float)lim : v;
}

static inline float ClampMax(float v, const int &lim)
{
    return (v > lim) ? (float)lim : v;
}

/* Makes the rows of a matrix perpendicular and of length one: row 2 keeps its direction, row 1 is only the rough
   up direction, row 3 is copied. */
static inline void Orthonormalize(Mat4 *out, const Mat4 *in)
{
    FUN_00022518(&out->r2, &in->r2);
    out->r2.w = 0.0f;
    FUN_000224f8(&out->r0, &in->r1, &out->r2);
    FUN_00022518(&out->r0, &out->r0);
    out->r0.w = 0.0f;
    FUN_000224f8(&out->r1, &out->r2, &out->r0);
    out->r3 = in->r3;
}

extern "C" void FUN_0005bc58(Camera *cam)
{
    float aspect = cam->viewH / cam->viewW;
    cam->prevWorld = cam->world;
    cam->prevView = cam->view;
    cam->vp.offsetX = (float)cam->viewX;
    cam->vp.offsetY = (float)cam->viewY;
    cam->vp.left = cam->viewLeft;
    cam->vp.top = cam->viewTop;
    cam->vp.right = cam->vp.left + cam->viewW - 1.0f;
    cam->vp.bottom = cam->vp.top + cam->viewH - 1.0f;
    cam->vp.screenX = 1808.0f;
    cam->vp.screenY = 1912.0f;
    CamViewport *vp = &cam->vp;
    vp->left = ClampMin(vp->left, DAT_002d0f78);
    vp->right = ClampMax(vp->right, DAT_002d0f7c);
    vp->top = ClampMin(vp->top, DAT_002d0f80);
    vp->bottom = ClampMax(vp->bottom, DAT_002d0f84);
    cam->nearZ = cam->lensNear;
    cam->farZ = cam->lensFar;
    cam->frustRight = cam->lensNear * cam->tanHalfFov;
    cam->frustTop = aspect * (cam->lensNear * cam->tanHalfFov);
    cam->frustLeft = -cam->frustRight;
    cam->frustBottom = -cam->frustTop;
    cam->frustLeft = cam->frustLeft * ((cam->centerX - vp->left) / (0.5f * cam->viewW));
    cam->frustRight = cam->frustRight * ((1.0f + vp->right - cam->centerX) / (0.5f * cam->viewW));
    cam->frustBottom = cam->frustBottom * ((cam->centerY - vp->top) / (0.5f * cam->viewH));
    cam->frustTop = cam->frustTop * ((1.0f + vp->bottom - cam->centerY) / (0.5f * cam->viewH));
    FUN_0004d374(&cam->world, &cam->eye, &cam->at, &cam->up);
    cam->view.r1 = cam->up;
    cam->view.r2 = cam->at;
    cam->view.r3 = cam->eye;
    Orthonormalize(&cam->view, &cam->view);
    if (cam->mirror) {
        static const LibMat4 s_mirror(-DAT_002bc410.GetAxisX(), DAT_002bc410.GetAxisY(),
                                      DAT_002bc410.GetAxisZ(), DAT_002bc410.GetPos());
        FUN_00022570(&cam->world, &s_mirror, &cam->world);
        cam->view = FUN_00052e18(&cam->world);
    }
    FUN_0005c374(cam);
}
