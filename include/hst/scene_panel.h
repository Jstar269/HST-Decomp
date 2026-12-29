#ifndef HST_SCENE_PANEL_H
#define HST_SCENE_PANEL_H

/* Scene object with an item list and a current panel (once-per-update scene step, 0x001c6354). C++ only. */

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same functions have other addresses there. */
#ifdef HST_SHARING_MAIN
#define SceneCapture DAT_003ba4b0
#define SceneCaptureRequest FUN_00050cac
#define SceneCaptureSheet FUN_00050e10
#define SheetSetUnk18 FUN_00051d38
#define SheetBegin FUN_00051e30
#define SheetDrawQuad FUN_00052354
#define SheetEnd FUN_000522c0
#define MoviePicture DAT_003f3b4c
#define MoviePictureDraw FUN_002a2db8
#else
#define SceneCapture DAT_00311170
#define SceneCaptureRequest FUN_000503d0
#define SceneCaptureSheet FUN_00050534
#define SheetSetUnk18 FUN_00051398
#define SheetBegin FUN_00051490
#define SheetDrawQuad FUN_00051894
#define SheetEnd FUN_0005185c
#define MoviePicture DAT_0034a81c
#define MoviePictureDraw FUN_002917ac
#endif

struct Sheet;

extern "C" {
extern char SceneCapture[];                 /* the captured screen */
extern int MoviePicture;                    /* the material of the movie player ("PsmfPlayerMaterial") */
void SceneCaptureRequest(char *capture, float z);
Sheet *SceneCaptureSheet(char *capture);
void SheetSetUnk18(Sheet *, float);
void SheetBegin(Sheet *, int, int, int, int, int, int);
void SheetDrawQuad(Sheet *, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float z,
                   unsigned int color);
void SheetEnd(Sheet *);
void MoviePictureDraw(int);
}

struct ScenePanelItem {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual int v34();
    char pad04[0x54 - 4];
    unsigned char active;
};

struct ScenePanelIter {
    ScenePanelItem **mIt;
    ScenePanelIter(ScenePanelItem **p) : mIt(p) {}
};
inline bool operator==(const ScenePanelIter &a, const ScenePanelIter &b) { return a.mIt == b.mIt; }
inline bool operator!=(const ScenePanelIter &a, const ScenePanelIter &b) { return !(a == b); }

struct ScenePanelItems {
    ScenePanelItem **data;
    int size;
    ScenePanelIter begin() const { return ScenePanelIter(data); }
    ScenePanelIter end() { return ScenePanelIter(data + size); }
};

struct ScenePanelOwner {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
};

struct ScenePanelColor {
    union {
        struct {
            unsigned char r, g, b, a;
        } part;
        unsigned int rgba;
    } u;
    ScenePanelColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        u.part.r = r;
        u.part.g = g;
        u.part.b = b;
        u.part.a = a;
    }
    operator unsigned int() const { return u.rgba; }
};

enum { PANEL_OPEN = 2, PANEL_TIMED = 12 };

struct ScenePanel {
    char pad00[4];
    int state;                  /* 0x04 */
    int tick;                   /* 0x08 */
    char pad0c[0x20 - 0xc];
    ScenePanelOwner *owner;     /* 0x20 */
    char pad24[0x61 - 0x24];
    unsigned char shown;        /* 0x61 */
    unsigned char pending;      /* 0x62 the screen is not captured yet */
    unsigned char ready;        /* 0x63 */
    char pad64[0xfc - 0x64];
    int limit;                  /* 0xfc */

    bool IsShown() const { return shown; }
    void DrawBackground();
};

/* Draws the captured screen in four strips behind the panel, or asks for the capture first. */
inline void ScenePanel::DrawBackground()
{
    if (!IsShown())
        return;
    if (pending) {
        SceneCaptureRequest(SceneCapture, 3999.9f);
        pending = 0;
        return;
    }
    Sheet *sheet = SceneCaptureSheet(SceneCapture);
    if (sheet) {
        SheetSetUnk18(sheet, 0.0f);
        ScenePanelColor grey(128, 128, 128, 128);
        float x = 0.0f;
        SheetBegin(sheet, 0, 0, 480, 272, 0, 0);
        for (int i = 0; i < 4; i++) {
            SheetDrawQuad(sheet, x, 0.0f, x, 0.0f, x + 120.0f, 272.0f, x + 120.0f, 272.0f, 0.0f, grey);
            x += 120.0f;
        }
        SheetEnd(sheet);
    }
}

struct ScenePanelScene {
    char pad00[0x40];
    ScenePanelItems items;      /* 0x40 */
    char pad48[0x15c - 0x48];
    ScenePanel *panel;          /* 0x15c */
    char pad160[0x18c - 0x160];
    unsigned char notify;       /* 0x18c */

    void DrawPanel();
};

/* The current panel with what lies behind it. */
inline void ScenePanelScene::DrawPanel()
{
    ScenePanel *p = panel;
    if (p->IsShown())
        p->DrawBackground();
    switch (p->state) {
    case PANEL_OPEN:
        if (p->ready)
            p->owner->v14();
        break;
    case PANEL_TIMED:
        if (MoviePicture != 0 && p->tick >= p->limit)
            MoviePictureDraw(MoviePicture);
        break;
    }
}

#endif
