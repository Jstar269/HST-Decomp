/* The score board of a match: its sprites, the digits that turn over like the leaves of a flip clock and the lamps next to
   them. Used by 0xf4260 (EBOOT.BIN) and 0xf9954 (hstp_trans_main.prx). */
#ifndef HST_SCORE_BOARD_H
#define HST_SCORE_BOARD_H

#define SPRITE_COUNT 84
#define SPRITE_DIGIT 46         /* four for each player: old tens and ones, new tens and ones */
#define SPRITE_LAMP_LEFT 54     /* one for each player */
#define SPRITE_LAMP_RIGHT 56
#define FIRST_SMALL_SPRITE 68
#define SMALL_SCALE 0.4f
#define BLINK_FRAMES 60
#define SLIDE_START 20
#define SLIDE_RATE 0.3f
#define SLIDE_DISTANCE 128.0f
#define PERCENT(x) ((x) * 128 / 100)

struct Sprite {
    unsigned color;             /* 0x00 alpha, blue, green, red */
    short x0, y0;               /* 0x04 */
    short x1, y1;               /* 0x08 */
    char pad0c[0x18];
    int frame;                  /* 0x24 */
    int last_frame;             /* 0x28 */

    void SetFrame(int f) { frame = f; last_frame = f; }
    void SetRed(unsigned char v) { color = v | (color & ~0xff); }
    void SetGreen(unsigned char v) { color = (v << 8) | (color & ~0xff00); }
    void SetBlue(unsigned char v) { color = (v << 16) | (color & ~0xff0000); }
    void SetAlpha(unsigned char v) { color = (v << 24) | (color & 0xffffff); }
};

struct Layer {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x7c];
    float x;                    /* 0x80 */
};

struct ScoreBoard {
    char pad000[0x68];
    Sprite *sprite[SPRITE_COUNT];   /* 0x068 */
    Layer *layer;               /* 0x1b8 */
    char pad1bc[8];
    int time;                   /* 0x1c4 */
    float slide;                /* 0x1c8 1 away from the screen, 0 in place */
    short x[2][2];              /* 0x1cc for each player: tens, ones */
    short y[2][2];              /* 0x1d4 */
    bool changed[2][2];         /* 0x1dc */
    char pad1e0[0x1c];
    short other_x[2];           /* 0x1fc */
    short other_y[2];           /* 0x200 */
    char pad204[0x14];
    unsigned char show_all;     /* 0x218 */
};

/* One step of a leaf: offsets of its corners and its alpha in per cent. */
struct Leaf {
    short x0, y0;
    short x1, y1;
    short alpha;
};

struct SpriteDef {
    int layer;
    const char *name;
    int frame;
};

struct Match {
    int GetGames(int player) const { return games[player]; }
    int GetPoints(int player) const { return points[player]; }

    char pad00[0xb8];
    int games[2];               /* 0xb8 */
    char padc0[4];
    int points[2];              /* 0xc4 */
};

#endif
