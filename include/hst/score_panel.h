/* Score panel of a tennis match: its sprites, the texts under it and the values it shows. Field names are a guess from the
   sources that use them. */
#ifndef HST_SCORE_PANEL_H
#define HST_SCORE_PANEL_H

enum { SCORE_SIDES = 2, SCORE_MARKS = 21 };

struct ScoreCursor {
    virtual void s0();
    virtual void Show(int off);         /* slot 1 */
};

/* Sprite whose first and current tile are written together. */
struct ScoreSprite {
    unsigned color;                     /* 0x00 */
    char pad04[0x24 - 4];
    int tile;                           /* 0x24 */
    int firstTile;                      /* 0x28 */
    void SetTile(int t) { tile = t; firstTile = t; }
};

struct ScoreVec4 { float x, y, z, w; } __attribute__((aligned(16)));

struct ScoreText {
    char pad00[0xf8];
    const char *text;                   /* 0xf8 */
    char padfc[0x118 - 0xfc];
    unsigned shadow;                    /* 0x118 */
    int pad11c;
    ScoreVec4 shadowColor;              /* 0x120 */
    char pad130[8];
    int align;                          /* 0x138 */
};

/* Row of the sprite table (12 bytes). */
struct ScoreSpriteDef {
    int group;
    const char *name;
    int tile;                           /* 0x08 the sprite's first tile */
    int Tile(int n) const { return tile + n; }
};

/* Digits of one score in the tables: with a single set there is room for three. */
inline int ScoreDigits(int count) { return count == 1 ? 3 : 1; }

struct ScorePanel {
    char pad00[0x58];
    ScoreCursor *cursor;                /* 0x58 */
    char pad5c[0x68 - 0x5c];
    ScoreSprite *sprite[28];            /* 0x68 */
    ScoreText *mark[SCORE_SIDES];       /* 0xd8 */
    char pade0[0x11c - 0xe0];
    int points[SCORE_SIDES];            /* 0x11c */
    int unk124[2];
    unsigned char tieBreak;             /* 0x12c */
    unsigned char gamePoint;            /* 0x12d */
    unsigned char setPoint;             /* 0x12e */
    unsigned char matchPoint;           /* 0x12f */
    char pad130[4];
    int count;                          /* 0x134 */
};

struct ScoreRules {
    char pad00[0xb4];
    int games;                          /* 0xb4 */
    char padb8[8];
    int sets;                           /* 0xc0 */
};

#endif
