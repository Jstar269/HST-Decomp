/* HSTMATCH module=hstp_trans_main.prx start=0x002652c8 end=0x00265b24 symbol=FUN_002652c8 lang=c++ */
/* Reconstruction by an AI agent: port of adhoc_view_00254e18.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern void *DAT_003e1a08;
extern char DAT_003a5aec[], DAT_003a5b08[], DAT_003a5b24[], DAT_003a5b40[], DAT_003a5b64[], DAT_003a5b88[], DAT_003a5bac[], DAT_003a5bc4[], DAT_003a5be0[], DAT_003a5bfc[], DAT_003a5c18[], DAT_003a5c34[], DAT_003a5c50[], DAT_003a5c6c[], DAT_003a5c88[], DAT_003a5ca4[], DAT_003a5cc0[], DAT_003a5cdc[], DAT_003a5cf8[], DAT_003a5d14[], DAT_003a5d2c[], DAT_003a5d44[], DAT_003a5d5c[], DAT_003a5d78[], DAT_003a5d94[], DAT_003a5db0[], DAT_003a5dd4[], DAT_003a5df8[], DAT_003a5e1c[], DAT_003a5e34[], DAT_003a5e50[], DAT_003a5e6c[], DAT_003a5e88[], DAT_003a5ea4[], DAT_003a5ec0[], DAT_003a5edc[], DAT_003a5ef8[], DAT_003a5f14[], DAT_003a5f30[], DAT_003a5f4c[], DAT_003a5f68[], DAT_003a5f84[], DAT_003a5f9c[], DAT_003a5fb4[];
CsvReader *FUN_0008f17c(void *);
float FUN_00066bb0(CsvReader *, char *, int);
float FUN_0000c018(float);
void FUN_0026340c(ViewSetup *, Scene *);
}

inline void setFov(Scene *scene, float fov)
{
    scene->fov = fov;
    scene->tanHalfFov = FUN_0000c018(0.008726646f * scene->fov);
}

/* Read the camera, lights and ambient colour of the ad hoc menu (singles or doubles) from the settings table and build
   the view of every player. */
extern "C" void FUN_002652c8(AdhocView *self)
{
    float eyeX, eyeY, eyeZ, targetX, targetY, targetZ, fov;
    float dir1X, dir1Y, dir1Z, color1R, color1G, color1B;
    float dir2X, dir2Y, dir2Z, color2R, color2G, color2B;
    float ambientR, ambientG, ambientB;
    CsvReader *csv = FUN_0008f17c(DAT_003e1a08);
    if (self->count < 3) {
        eyeX = FUN_00066bb0(csv, DAT_003a5aec, 2);
        eyeY = FUN_00066bb0(csv, DAT_003a5b08, 2);
        eyeZ = FUN_00066bb0(csv, DAT_003a5b24, 2);
        targetX = FUN_00066bb0(csv, DAT_003a5b40, 2);
        targetY = FUN_00066bb0(csv, DAT_003a5b64, 2);
        targetZ = FUN_00066bb0(csv, DAT_003a5b88, 2);
        fov = FUN_00066bb0(csv, DAT_003a5bac, 2);
        dir1X = FUN_00066bb0(csv, DAT_003a5bc4, 2);
        dir1Y = FUN_00066bb0(csv, DAT_003a5be0, 2);
        dir1Z = FUN_00066bb0(csv, DAT_003a5bfc, 2);
        color1R = FUN_00066bb0(csv, DAT_003a5c18, 2) / 255.0f;
        color1G = FUN_00066bb0(csv, DAT_003a5c34, 2) / 255.0f;
        color1B = FUN_00066bb0(csv, DAT_003a5c50, 2) / 255.0f;
        dir2X = FUN_00066bb0(csv, DAT_003a5c6c, 2);
        dir2Y = FUN_00066bb0(csv, DAT_003a5c88, 2);
        dir2Z = FUN_00066bb0(csv, DAT_003a5ca4, 2);
        color2R = FUN_00066bb0(csv, DAT_003a5cc0, 2) / 255.0f;
        color2G = FUN_00066bb0(csv, DAT_003a5cdc, 2) / 255.0f;
        color2B = FUN_00066bb0(csv, DAT_003a5cf8, 2) / 255.0f;
        ambientR = FUN_00066bb0(csv, DAT_003a5d14, 2) / 255.0f;
        ambientG = FUN_00066bb0(csv, DAT_003a5d2c, 2) / 255.0f;
        ambientB = FUN_00066bb0(csv, DAT_003a5d44, 2) / 255.0f;
    } else {
        eyeX = FUN_00066bb0(csv, DAT_003a5d5c, 2);
        eyeY = FUN_00066bb0(csv, DAT_003a5d78, 2);
        eyeZ = FUN_00066bb0(csv, DAT_003a5d94, 2);
        targetX = FUN_00066bb0(csv, DAT_003a5db0, 2);
        targetY = FUN_00066bb0(csv, DAT_003a5dd4, 2);
        targetZ = FUN_00066bb0(csv, DAT_003a5df8, 2);
        fov = FUN_00066bb0(csv, DAT_003a5e1c, 2);
        dir1X = FUN_00066bb0(csv, DAT_003a5e34, 2);
        dir1Y = FUN_00066bb0(csv, DAT_003a5e50, 2);
        dir1Z = FUN_00066bb0(csv, DAT_003a5e6c, 2);
        color1R = FUN_00066bb0(csv, DAT_003a5e88, 2) / 255.0f;
        color1G = FUN_00066bb0(csv, DAT_003a5ea4, 2) / 255.0f;
        color1B = FUN_00066bb0(csv, DAT_003a5ec0, 2) / 255.0f;
        dir2X = FUN_00066bb0(csv, DAT_003a5edc, 2);
        dir2Y = FUN_00066bb0(csv, DAT_003a5ef8, 2);
        dir2Z = FUN_00066bb0(csv, DAT_003a5f14, 2);
        color2R = FUN_00066bb0(csv, DAT_003a5f30, 2) / 255.0f;
        color2G = FUN_00066bb0(csv, DAT_003a5f4c, 2) / 255.0f;
        color2B = FUN_00066bb0(csv, DAT_003a5f68, 2) / 255.0f;
        ambientR = FUN_00066bb0(csv, DAT_003a5f84, 2) / 255.0f;
        ambientG = FUN_00066bb0(csv, DAT_003a5f9c, 2) / 255.0f;
        ambientB = FUN_00066bb0(csv, DAT_003a5fb4, 2) / 255.0f;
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
            FUN_0026340c(&self->view, self->scene[i]);
        }
    }
}
