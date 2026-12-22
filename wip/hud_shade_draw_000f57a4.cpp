/* HSTMATCH module=EBOOT.BIN start=0x000f57a4 end=0x000f5ba8 symbol=FUN_000f57a4 lang=c++ */
struct Color {
  unsigned char r, g, b, a;
};

struct PlayerPanel {
  char pad00[8];
  int offX;                            /* 0x08 */
  int offY;                            /* 0x0c */
};

struct HudPlayer {
  char pad00[0x788];
  PlayerPanel panel;                   /* 0x788 */
};

struct Game {
  char pad0[0x70];
  HudPlayer *players[6];               /* 0x70 */
};

struct QuadRect {
  unsigned int color;                  /* 0x00 */
  short x0;                            /* 0x04 */
  short y0;                            /* 0x06 */
  short x1;                            /* 0x08 */
  short y1;                            /* 0x0a */
  short h;                             /* 0x0c */
};

struct FadeSrc {
  char pad00[0x60];
  float x;                             /* 0x60 */
  float y;                             /* 0x64 */
  char pad68[0x78 - 0x68];
  float alpha;                         /* 0x78 */
};

struct HudShade {
  char pad00[0x54];
  unsigned char hidden;                /* 0x54 */
  char pad55[3];
  FadeSrc *src;                        /* 0x58 */
  char pad5c[0xe0 - 0x5c];
  QuadRect *quadA[2];                  /* 0xe0 */
  QuadRect *quadB[2];                  /* 0xe8 */
};

struct MatchCfg {
  char pad00[0x45];
  unsigned char single;                /* 0x45 */
};

extern Game *DAT_003386b0;
extern MatchCfg *DAT_00338b44;

extern "C" {
void FUN_001031e8();
void FUN_00051490(PlayerPanel *, int, int, int, int, int, int);
void FUN_00051894(float, float, float, float, float, float, float, float, float, PlayerPanel *, Color);
void FUN_0005185c(PlayerPanel *);
}

static inline void DrawShade(FadeSrc *src, QuadRect *q, HudPlayer *pl)
{
    PlayerPanel *panel = &pl->panel;
    int ox = panel->offX;
    int oy = panel->offY;
    q->x1 = q->x0 + ox;
    q->y1 = q->y0 + oy;
    unsigned int val = ((unsigned int)(unsigned char)(int)(src->alpha * 128.0f) << 24) | 0x808080;
    q->color = val;
    Color c;
    c.r = (unsigned char)val;
    c.g = (unsigned char)(val >> 8);
    c.b = (unsigned char)(val >> 16);
    c.a = (unsigned char)(val >> 24);
    float ax = 0.0f;
    float one = 1.0f;
    float two = 2.0f;
    int dx = q->x1 - q->x0;
    int dy = q->y1 - q->y0;
    int px = (int)(src->x + (float)q->x0 + ax * (float)dx / two);
    int py = (int)(src->y + (float)q->y0 + ax * (float)dy / two);
    FUN_00051490(panel, 0, 0, 480, 272, 0, 0);
    float scale = 32.0f / (float)ox;
    FUN_00051894(0.0f, 0.0f, (float)px, (float)py, (float)dx, (float)dy,
                 (float)px + one * ((float)dx * scale), (float)py + one * ((float)dy * scale),
                 (float)q->h, panel, c);
    FUN_0005185c(panel);
}

extern "C" void FUN_000f57a4(HudShade *self)
{
    if (self->hidden == 0) {
        FUN_001031e8();
        for (int i = 0; i < 2; i++) {
            FadeSrc *src = self->src;
            DrawShade(src, self->quadA[i], DAT_003386b0->players[i]);
            if (DAT_00338b44->single == 0)
                DrawShade(src, self->quadB[i], DAT_003386b0->players[i + 2]);
        }
    }
}
// near miss (typed): 257/257 words, 160 differ; self spills to stack and saved registers rotate; ~16 compiles. Not reviewed.
// near miss from lane hst-hud-near (unreviewed)
