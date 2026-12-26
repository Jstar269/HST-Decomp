/* HSTMATCH module=hstp_trans_main.prx start=0x002c485c end=0x002c5398 symbol=__ct__8HitGuideFv lang=c++ */
/* Reconstruction by an AI agent: port of hit_guide_ctor_002b4d9c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#pragma inline_depth(8)
#include "hst/hit_guide.h"

typedef unsigned char u8;

/* Part of the texture for a mark, in cells of 32 pixels. */
struct Cells {
    short x0, y0, x1, y1;
};

extern "C" {
extern const Cells DAT_002dc7dc[MARK_KINDS];
extern HitGuide *DAT_003f491c;          /* g_pShotTarget */
extern const char DAT_003ac3ac[];       /* "data/menu/shotline/line1" */
extern const char DAT_003ac35c[], DAT_003ac388[], DAT_003ac39c[]; /* the text, the condition and the file of the assertion */
void FUN_00051ad8(Canvas *, const char *path, int);
void FUN_00051d38(Canvas *, float);
void FUN_00051d9c(Canvas *, int);
void FUN_00051da4(Canvas *, int, int);
void FUN_0005b224(Primitive *, int, int vertices, int, int, int);
void FUN_0005b3a0(Primitive *);
void FUN_0005b3fc(Primitive *, int);
}

/* Loads the texture of the marks and builds a flat square for each kind of mark. */
HitGuide::HitGuide() : on(0), hit(0.0f, 0.0f, 0.0f, 0.0f)
{
    if (!(DAT_003f491c == 0)) {
        AssertFailed(DAT_003ac35c, DAT_003ac388, DAT_003ac39c, 36);
        for (;;) {}
    }
    DAT_003f491c = this;
    aim.showReach = 1;
    aim.showArrow = 0;
    aim.shiftX = 0.0f;
    aim.shiftZ = 0.0f;
    aim.width = 0.0f;
    aim.left = 0.0f;
    aim.right = 0.0f;
    aim.back = 1;
    aim.spin = 0;
    aim.alpha = 1.0f;
    unk960 = 0;
    FUN_00051ad8(&canvas, DAT_003ac3ac, 0);
    FUN_00051d38(&canvas, 2070.0f);
    FUN_00051da4(&canvas, 1, 1);
    FUN_00051d9c(&canvas, 1);
    float size = 1.0f;
    float width = (float)canvas.width;
    float height = (float)canvas.height;
    for (unsigned i = 0; i < MARK_KINDS; i++) {
        float u0 = 32.0f * DAT_002dc7dc[i].x0 / width;
        float v0 = 32.0f * DAT_002dc7dc[i].y0 / height;
        float u1 = 32.0f * DAT_002dc7dc[i].x1 / width;
        float v1 = 32.0f * DAT_002dc7dc[i].y1 / height;
        FUN_0005b224(&mark[i], 1, STRIP_VERTICES, 1, 1, 0);
        for (int j = 0; j < 2; j++) {
            FUN_0005b3a0(&mark[i]);
            mark[i].SetColor(0, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
            mark[i].SetColor(1, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
            mark[i].SetColor(2, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
            mark[i].SetColor(3, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
            mark[i].SetTexel(0, u0, v0, 1.0f);
            mark[i].SetTexel(1, u1, v0, 1.0f);
            mark[i].SetTexel(2, u0, v1, 1.0f);
            mark[i].SetTexel(3, u1, v1, 1.0f);
            mark[i].SetPos(0, -size, 0.0f, size);
            mark[i].SetPos(1, size, 0.0f, size);
            mark[i].SetPos(2, -size, 0.0f, -size);
            mark[i].SetPos(3, size, 0.0f, -size);
            FUN_0005b3fc(&mark[i], STRIP_VERTICES);
        }
    }
}
