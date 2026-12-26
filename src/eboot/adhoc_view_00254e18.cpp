/* HSTMATCH module=EBOOT.BIN start=0x00254e18 end=0x00255674 symbol=FUN_00254e18 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, after menu_lady_view_001d630c.cpp; exact match verified; names and types await human review. */
#include "hst/view_setup.h"

struct AdhocView {
    char pad000[0x60];
    Scene *scene[4];                    /* 0x60 one for each player */
    ViewSetup view;                     /* 0x70 */
    char padF0[0xf8 - 0xf0];
    int count;                          /* 0xf8 */
};

struct CsvReader;

extern "C" {
extern void *DAT_003386c8;
extern char DAT_002fcf44[], DAT_002fcf60[], DAT_002fcf7c[], DAT_002fcf98[], DAT_002fcfbc[], DAT_002fcfe0[], DAT_002fd004[], DAT_002fd01c[], DAT_002fd038[], DAT_002fd054[], DAT_002fd070[], DAT_002fd08c[], DAT_002fd0a8[], DAT_002fd0c4[], DAT_002fd0e0[], DAT_002fd0fc[], DAT_002fd118[], DAT_002fd134[], DAT_002fd150[], DAT_002fd16c[], DAT_002fd184[], DAT_002fd19c[], DAT_002fd1b4[], DAT_002fd1d0[], DAT_002fd1ec[], DAT_002fd208[], DAT_002fd22c[], DAT_002fd250[], DAT_002fd274[], DAT_002fd28c[], DAT_002fd2a8[], DAT_002fd2c4[], DAT_002fd2e0[], DAT_002fd2fc[], DAT_002fd318[], DAT_002fd334[], DAT_002fd350[], DAT_002fd36c[], DAT_002fd388[], DAT_002fd3a4[], DAT_002fd3c0[], DAT_002fd3dc[], DAT_002fd3f4[], DAT_002fd40c[];
CsvReader *FUN_0008d9a0(void *);
float FUN_000657e4(CsvReader *, char *, int);
float FUN_0000c000(float);
void FUN_002530b8(ViewSetup *, Scene *);
}

inline void setFov(Scene *scene, float fov)
{
    scene->fov = fov;
    scene->tanHalfFov = FUN_0000c000(0.008726646f * scene->fov);
}

/* Read the camera, lights and ambient colour of the ad hoc menu (singles or doubles) from the settings table and build
   the view of every player. */
extern "C" void FUN_00254e18(AdhocView *self)
{
    float eyeX, eyeY, eyeZ, targetX, targetY, targetZ, fov;
    float dir1X, dir1Y, dir1Z, color1R, color1G, color1B;
    float dir2X, dir2Y, dir2Z, color2R, color2G, color2B;
    float ambientR, ambientG, ambientB;
    CsvReader *csv = FUN_0008d9a0(DAT_003386c8);
    if (self->count < 3) {
        eyeX = FUN_000657e4(csv, DAT_002fcf44, 2);
        eyeY = FUN_000657e4(csv, DAT_002fcf60, 2);
        eyeZ = FUN_000657e4(csv, DAT_002fcf7c, 2);
        targetX = FUN_000657e4(csv, DAT_002fcf98, 2);
        targetY = FUN_000657e4(csv, DAT_002fcfbc, 2);
        targetZ = FUN_000657e4(csv, DAT_002fcfe0, 2);
        fov = FUN_000657e4(csv, DAT_002fd004, 2);
        dir1X = FUN_000657e4(csv, DAT_002fd01c, 2);
        dir1Y = FUN_000657e4(csv, DAT_002fd038, 2);
        dir1Z = FUN_000657e4(csv, DAT_002fd054, 2);
        color1R = FUN_000657e4(csv, DAT_002fd070, 2) / 255.0f;
        color1G = FUN_000657e4(csv, DAT_002fd08c, 2) / 255.0f;
        color1B = FUN_000657e4(csv, DAT_002fd0a8, 2) / 255.0f;
        dir2X = FUN_000657e4(csv, DAT_002fd0c4, 2);
        dir2Y = FUN_000657e4(csv, DAT_002fd0e0, 2);
        dir2Z = FUN_000657e4(csv, DAT_002fd0fc, 2);
        color2R = FUN_000657e4(csv, DAT_002fd118, 2) / 255.0f;
        color2G = FUN_000657e4(csv, DAT_002fd134, 2) / 255.0f;
        color2B = FUN_000657e4(csv, DAT_002fd150, 2) / 255.0f;
        ambientR = FUN_000657e4(csv, DAT_002fd16c, 2) / 255.0f;
        ambientG = FUN_000657e4(csv, DAT_002fd184, 2) / 255.0f;
        ambientB = FUN_000657e4(csv, DAT_002fd19c, 2) / 255.0f;
    } else {
        eyeX = FUN_000657e4(csv, DAT_002fd1b4, 2);
        eyeY = FUN_000657e4(csv, DAT_002fd1d0, 2);
        eyeZ = FUN_000657e4(csv, DAT_002fd1ec, 2);
        targetX = FUN_000657e4(csv, DAT_002fd208, 2);
        targetY = FUN_000657e4(csv, DAT_002fd22c, 2);
        targetZ = FUN_000657e4(csv, DAT_002fd250, 2);
        fov = FUN_000657e4(csv, DAT_002fd274, 2);
        dir1X = FUN_000657e4(csv, DAT_002fd28c, 2);
        dir1Y = FUN_000657e4(csv, DAT_002fd2a8, 2);
        dir1Z = FUN_000657e4(csv, DAT_002fd2c4, 2);
        color1R = FUN_000657e4(csv, DAT_002fd2e0, 2) / 255.0f;
        color1G = FUN_000657e4(csv, DAT_002fd2fc, 2) / 255.0f;
        color1B = FUN_000657e4(csv, DAT_002fd318, 2) / 255.0f;
        dir2X = FUN_000657e4(csv, DAT_002fd334, 2);
        dir2Y = FUN_000657e4(csv, DAT_002fd350, 2);
        dir2Z = FUN_000657e4(csv, DAT_002fd36c, 2);
        color2R = FUN_000657e4(csv, DAT_002fd388, 2) / 255.0f;
        color2G = FUN_000657e4(csv, DAT_002fd3a4, 2) / 255.0f;
        color2B = FUN_000657e4(csv, DAT_002fd3c0, 2) / 255.0f;
        ambientR = FUN_000657e4(csv, DAT_002fd3dc, 2) / 255.0f;
        ambientG = FUN_000657e4(csv, DAT_002fd3f4, 2) / 255.0f;
        ambientB = FUN_000657e4(csv, DAT_002fd40c, 2) / 255.0f;
    }
    for (int i = 0; i < self->count; i++) {
        if (self->scene[i] != 0) {
            self->view.SetEye(Vec4(eyeX, eyeY, eyeZ, 1.0f));
            self->view.SetTarget(Vec4(targetX, targetY, targetZ, 1.0f));
            setFov(self->scene[i], fov);
            self->view.SetDir1(Vec4(dir1X, dir1Y, dir1Z, 0.0f));
            self->view.SetDir2(Vec4(dir2X, dir2Y, dir2Z, 0.0f));
            self->view.SetColor1(Vec4(color1R, color1G, color1B, 1.0f));
            self->view.SetColor2(Vec4(color2R, color2G, color2B, 1.0f));
            self->view.SetAmbient(Vec4(ambientR, ambientG, ambientB, 1.0f));
            FUN_002530b8(&self->view, self->scene[i]);
        }
    }
}
