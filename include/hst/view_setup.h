/* Camera, lights and ambient colour of a small 3D view of a character in a menu; FUN_002530b8 applies them to the scene. */
#ifndef HST_VIEW_SETUP_H
#define HST_VIEW_SETUP_H

struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct ViewSetup {
    Vec4 eye;
    Vec4 target;
    char pad20[0x10];
    Vec4 dir1;
    Vec4 dir2;
    Vec4 color1;
    Vec4 color2;
    Vec4 ambient;
    void SetEye(Vec4 v) { eye = v; }
    void SetTarget(Vec4 v) { target = v; }
    void SetDir1(Vec4 v) { dir1 = v; }
    void SetDir2(Vec4 v) { dir2 = v; }
    void SetColor1(Vec4 v) { color1 = v; }
    void SetColor2(Vec4 v) { color2 = v; }
    void SetAmbient(Vec4 v) { ambient = v; }
};

struct Scene {
    char pad000[0x200];
    float fov;                          /* 0x200 */
    char pad204[0x10];
    float tanHalfFov;                   /* 0x214 */
};

#endif
