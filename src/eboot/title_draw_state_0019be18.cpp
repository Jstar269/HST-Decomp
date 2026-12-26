/* HSTMATCH module=EBOOT.BIN start=0x0019be18 end=0x0019c340 symbol=FUN_0019be18 lang=c++ rodata=0x002c2c54 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* TitleResource::DrawState (name from its error text): draws the picture of the current state of the title screen:
   the logo model at its frame, the background in two textures, the panels and the menu. */
#define TextureBegin FUN_00051490
#define TextureQuad FUN_00051894
#define TextureEnd FUN_0005185c
#define ModelUpdate FUN_00059174
#define ModelStep FUN_0005f0d8
#define ModelSetFrame FUN_0005f110
#define ModelFinish FUN_0005f1e8
#define PanelsDraw FUN_001031e8
#define MovieDraw FUN_002917ac
#define DebugPrint FUN_0019ab34
#define TITLE_MOVIE DAT_0034a81c
#define UNKNOWN_STATE DAT_002e1af4

enum { SCREEN_WIDTH = 480, SCREEN_HEIGHT = 272 };

enum { WHITE = 0x80808080 };

struct Texture {
    char pad00[0x48];
};

struct Model {
    char pad00[0x80];
    float frame;            /* 0x80 */
};

struct TitleMenu {
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void Draw();
};

struct TitleMovie;
struct TitleResource;

extern "C" {
void TextureBegin(Texture *, int x, int y, int width, int height, int a, int b);
void TextureQuad(Texture *, float u0, float v0, float x0, float y0, float u1, float v1, float x1,
                 float y1, float z,
                 unsigned color);
void TextureEnd(Texture *);
void ModelUpdate(Model *);
void ModelStep(Model *);
void ModelSetFrame(Model *, float frame);
void ModelFinish(Model *, int);
void PanelsDraw(TitleResource *);
void MovieDraw(TitleMovie *);
void DebugPrint(const char *format, ...);
extern TitleMovie *TITLE_MOVIE;
extern const char UNKNOWN_STATE[];
}

struct TitleResource {
    char pad00[0x54];
    Texture *textures;      /* 0x54: the picture and the strip below it */
    char pad58[0x64 - 0x58];
    int frame;              /* 0x64 */
    char pad68[0x8c - 0x68];
    Model *logo;            /* 0x8c */
    int state;              /* 0x90 */
    char pad94[0xa0 - 0x94];
    TitleMenu menu;         /* 0xa0 */

    void SetLogoFrame(int n)
    {
        Model *model = logo;
        ModelUpdate(model);
        ModelStep(model);
        ModelSetFrame(logo, n);
        logo->frame = n;
        ModelFinish(logo, 0);
    }
    void DrawBackground()
    {
        TextureBegin(&textures[0], 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
        TextureQuad(&textures[0], 0.0f, 0.0f, 0.0f, 0.0f, 480.0f, 272.0f, 480.0f, 272.0f, 255.0f, WHITE);
        TextureEnd(&textures[0]);
        TextureBegin(&textures[1], 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
        TextureQuad(&textures[1], 0.0f, 0.0f, 0.0f, 240.0f, 480.0f, 32.0f, 480.0f, 272.0f, 255.0f, WHITE);
        TextureEnd(&textures[1]);
    }
    void DrawPanels() { PanelsDraw(this); }
};

extern "C" void FUN_0019be18(TitleResource *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
    case 2:
        self->DrawBackground();
        self->DrawPanels();
        break;
    case 3:
        self->SetLogoFrame(self->frame);
        self->DrawBackground();
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 17:
    case 24:
    case 25:
    case 26:
    case 27:
        self->SetLogoFrame(self->frame);
        self->DrawBackground();
        self->DrawPanels();
        break;
    case 15:
    case 16:
        if (TITLE_MOVIE != 0)
            MovieDraw(TITLE_MOVIE);
        break;
    case 18:
    case 19:
        break;
    case 22:
        self->SetLogoFrame(self->frame);
        self->DrawBackground();
        self->DrawPanels();
    case 23:
        self->menu.Draw();
        break;
    default:
        DebugPrint(UNKNOWN_STATE, self->state);
        break;
    }
}
